/**
 * @file Signals.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <Mapping.h>
#include <Pins.h>
#include <Scale.h>
#include <Signals.h>
#include <TaskManagerIO.h>
#include <Smoothed.h>
#include <stm32yyxx_ll_adc.h>
using namespace Signals;

static int32_t readVref()
{
#ifdef __LL_ADC_CALC_VREFANALOG_VOLTAGE
  return (__LL_ADC_CALC_VREFANALOG_VOLTAGE(analogRead(AVREF), LL_ADC_RESOLUTION_12B));
#else
  return (VREFINT * 4096 / analogRead(AVREF)); // ADC sample to mV
#endif
}

static int32_t readTempSensor() {
#ifdef __LL_ADC_CALC_TEMPERATURE
  return (__LL_ADC_CALC_TEMPERATURE(readVref(), analogRead(ATEMP), LL_ADC_RESOLUTION_12B));
#elif defined(__LL_ADC_CALC_TEMPERATURE_TYP_PARAMS)
  return (__LL_ADC_CALC_TEMPERATURE_TYP_PARAMS(4300, 1430, 25, readVRef(), analogRead(ATEMP), LL_ADC_RESOLUTION_12B));
#endif
  return 0;
}

static SignalId MapVarSignal = NoSignal;
static unsigned int Variant = 0;

class SignalHandler : public Executable {
protected:
  SignalId IntSig;
  u_int8_t IntTask;
public:
  SignalHandler(SignalId Id) {
    IntSig = Id;
  }
  void SetTask(u_int8_t Task) {
    IntTask = Task;
  }
};
static SignalHandler *SignalHandlerTable[NoSignal];

class AnalogSignalHandler : public SignalHandler {
  float ActValue = 0.0;
  float MinValue = 0.0;
  float MaxValue = 0.0;
  Smoothed<float> Smooth;
  void ReadValue() {
    switch (SignalTable[IntSig].Type) {
      case CpuTemp:
        ActValue = readTempSensor();
        break;
      case AnalogIntInput:
        ActValue = ((float)(readVref()) / 1000.0);
        break;
      default:
        ActValue = Pins::ReadAnalog(Mapping::GetPin(IntSig, 0));
        break;
    }
    MinValue = (ActValue < MinValue) ? ActValue : MinValue;
    MaxValue = (MaxValue < ActValue) ? ActValue : MaxValue;
    Smooth.add(ActValue);
  }
public:
  AnalogSignalHandler(SignalId Id) : SignalHandler(Id) {
    Smooth.begin(SMOOTHED_EXPONENTIAL, SignalTable[Id].Smooth);
    Reset();
  }
  void exec() final {
    ReadValue();
  }
  void Reset() {
    switch (SignalTable[IntSig].Type) {
      case CpuTemp:
      case AnalogIntInput:
      case AnalogInput:
        ReadValue();
        break;
      default:
        ActValue = 0.0;
        break;
    }
    MinValue = ActValue;
    MaxValue = ActValue;
    Smooth.clear();
    Smooth.add(ActValue);
  }
  float GetActValue() {
    return ActValue;
  }
  float GetMinValue() {
    return MinValue;
  }
  float GetMaxValue() {
    return MaxValue;
  }
  float GetAvgValue() {
    return Smooth.get();
  }
  long GetRawValue() {
    switch (SignalTable[IntSig].Type) {
      case CpuTemp:
        return readTempSensor();
      default:
        return Pins::ReadAnalogRaw(Mapping::GetPin(IntSig, 0));
    }
  }
  void SetValue(float Value) {
    if (SignalTable[IntSig].Type == AnalogOutput) {
      ActValue = Value;
      Pins::WriteAnalog(Mapping::GetPin(IntSig, 0), Value);
      MinValue = (ActValue < MinValue) ? ActValue : MinValue;
      MaxValue = (MaxValue < ActValue) ? ActValue : MaxValue;
      Smooth.add(ActValue);
    }
  }
  void SetRawValue(long Value) {
    return Pins::WriteAnalogRaw(Mapping::GetPin(IntSig, 0), Value);
  }
};

class DigitalSignalHandler : public SignalHandler {
  bool ActValue = false;
  void ReadValue() {
    ActValue = Pins::ReadDigital(Mapping::GetPin(IntSig, 0));
  }
public:
  using SignalHandler::SignalHandler;
  void exec() final {
    ReadValue();
  }
  void Reset() {
    ActValue = false;
    ReadValue();
  }
  bool GetValue() {
    return ActValue;
  }
  void SetValue(bool Value) {
    ActValue = Value;
    Pins::WriteDigital(Mapping::GetPin(IntSig, 0), ActValue);
  }
};

static void ConfigSignal(SignalId Id) {
  if (Id >= NoSignal) {
    return;
  }
  if ((Mapping::NoOfPins(Id) <= 0) &&
      (SignalTable[Id].Type != CpuTemp) &&
      (SignalTable[Id].Type != AnalogIntInput)) {
    return;
  }
  long Int = SignalTable[Id].Interval;
  long AbsInt = (abs(Int) > 10) ? abs(Int) : 10;
  SignalHandler *SigHandler = NULL;
  if (Int) {
    switch (SignalTable[Id].Type) {
      case AnalogIntInput:
      case AnalogInput:
      case AnalogDiffInput:
      case CpuTemp:
        SigHandler = new AnalogSignalHandler(Id);
        break;
      case DigitalInput:
        SigHandler = new DigitalSignalHandler(Id);
        break;
    }
  }
  if (SigHandler) {
    u_int8_t Tsk = taskManager.scheduleFixedRate(AbsInt, SigHandler, TIME_MILLIS, true);
    SigHandler->SetTask(Tsk);
    SignalHandlerTable[Id] = SigHandler;
  } else {
    SignalHandlerTable[Id] = NULL;
  }
}

/**
 * @brief Initialise the Signals Module>
 *
 */
void Signals::Init() {
  for (SignalId n = FirstSignal; n < NoSignal; n = NextSignal(n)) {
    SignalHandlerTable[n] = NULL;
  }
  Pins::Init();
  Mapping::Init();
  Mapping::SwitchMap(0);

  // Search the MapVar Signal
  //
  MapVarSignal = (SignalId)0;
  while ((MapVarSignal != NoSignal) && (Type(MapVarSignal) != MappingVariant)) {
    MapVarSignal = NextSignal(MapVarSignal);
  }

  // MapVar Signal found read the Dip-Switches and switch
  // to the configured Variant
  //
  if (MapVarSignal != NoSignal) {
    byte Switches = Mapping::NoOfPins(MapVarSignal);
    if (Switches > 0) {
      Variant = 0;
      for (unsigned int n = 0; n < Switches; n++) {
        Variant = Variant << 1;
        if (Pins::ReadDigital(Mapping::GetPin(MapVarSignal, n))) {
          Variant += 1;
        }
      }
    } else {
      Variant = SignalTable[MapVarSignal].InitValue;
    }
    if (Variant > Mapping::MaxVariants) {
      Variant = 0;
    }
    Mapping::SwitchMap(Variant);
  }

  // Configure the Signals
  //
  for (SignalId Id = FirstSignal; Id < NoSignal; Id = NextSignal(Id)) {
    ConfigSignal(Id);
  }
}

void Signals::ResetSignal(SignalId Id) {
  if (!Active(Id)) {
    return;
  }
  switch (SignalTable[Id].Type) {
    case AnalogIntInput:
    case AnalogInput:
    case AnalogDiffInput:
    case CpuTemp: {
      AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler *>(SignalHandlerTable[Id]);
      SigHandler->Reset();
      break;
    }
    case DigitalInput: {
      DigitalSignalHandler *SigHandler = static_cast<DigitalSignalHandler *>(SignalHandlerTable[Id]);
      SigHandler->Reset();
      break;
    }
    default:
      break;
  }
}

bool Signals::GetDigitalValue(SignalId Id) {
  if ((!Active(Id)) || ((SignalTable[Id].Type != DigitalInput) && (SignalTable[Id].Type != DigitalOutput))) {
    return false;
  }
  DigitalSignalHandler *SigHandler = static_cast<DigitalSignalHandler*>(SignalHandlerTable[Id]);
  return SigHandler->GetValue();
}

float Signals::GetAnalogValue(SignalId Id, bool Unscaled) {
  if (!Active(Id)) {
    return NAN;
  }
  switch (SignalTable[Id].Type) {
    case AnalogIntInput:
    case AnalogInput:
    case AnalogDiffInput:
    case CpuTemp: {
      AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler*>(SignalHandlerTable[Id]);
      if (Unscaled) {
        return SigHandler->GetAvgValue();
      }
      return Scale::Scale(SigHandler->GetAvgValue(), SignalTable[Id].Gain, SignalTable[Id].Offset);
    }
    default:
      return NAN;
  }
}

float Signals::GetAnalogMin(SignalId Id, bool Unscaled) {
  if (!Active(Id)) {
    return NAN;
  }
  switch (SignalTable[Id].Type) {
    case AnalogIntInput:
    case AnalogInput:
    case AnalogDiffInput:
    case CpuTemp: {
      AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler*>(SignalHandlerTable[Id]);
      if (Unscaled) {
        return SigHandler->GetMinValue();
      }
      return Scale::Scale(SigHandler->GetMinValue(), SignalTable[Id].Gain, SignalTable[Id].Offset);
    }
    default:
      return NAN;
  }
}

float Signals::GetAnalogMax(SignalId Id, bool Unscaled) {
  if (!Active(Id)) {
    return NAN;
  }
  switch (SignalTable[Id].Type) {
    case AnalogIntInput:
    case AnalogInput:
    case AnalogDiffInput:
    case CpuTemp: {
      AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler*>(SignalHandlerTable[Id]);
      if (Unscaled) {
        return SigHandler->GetMaxValue();
      }
      return Scale::Scale(SigHandler->GetMaxValue(), SignalTable[Id].Gain, SignalTable[Id].Offset);
    }
    default:
      return NAN;
  }
}

float Signals::GetAnalogLast(SignalId Id, bool Unscaled) {
  if (!Active(Id)) {
    return NAN;
  }
  switch (SignalTable[Id].Type) {
    case AnalogIntInput:
    case AnalogInput:
    case AnalogDiffInput:
    case CpuTemp: {
      AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler*>(SignalHandlerTable[Id]);
      if (Unscaled) {
        return SigHandler->GetActValue();
      }
      return Scale::Scale(SigHandler->GetActValue(), SignalTable[Id].Gain, SignalTable[Id].Offset);
    }
    default:
      return NAN;
  }
}

long Signals::GetAnalogRaw(SignalId Id) {
  if ((!Active(Id)) || ((SignalTable[Id].Type != AnalogInput) && (SignalTable[Id].Type != AnalogOutput))) {
    return 0;
  }
  AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler*>(SignalHandlerTable[Id]);
  return SigHandler->GetRawValue();
}

void SetAnalogValue(SignalId Id, float Value, bool Unscaled) {
  if ((Active(Id)) && (SignalTable[Id].Type == AnalogOutput)) {
    AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler*>(SignalHandlerTable[Id]);
    if (Unscaled) {
      SigHandler->SetValue(Value);
    } else {
      SigHandler->SetValue(Scale::ScaleBack(Value, SignalTable[Id].Gain, SignalTable[Id].Offset));
    }
  }
}

void SetAnalogValueRaw(SignalId Id, long Value) {
  if ((Active(Id)) && (SignalTable[Id].Type == AnalogOutput)) {
    AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler*>(SignalHandlerTable[Id]);
    SigHandler->SetRawValue(Value);
  }
}

void SetDigitalValue(SignalId Id, bool Value) {
  if ((!Active(Id)) || (SignalTable[Id].Type != DigitalOutput)) {
    DigitalSignalHandler *SigHandler = static_cast<DigitalSignalHandler*>(SignalHandlerTable[Id]);
    SigHandler->SetValue(Value);
  }
}

/**
 * @brief Get the name of a Signal
 *
 * @param Id            The Signal which name we want
 * @return const char*  The name of the Signal or "NoSignal" if
 *                      the Signal is not known
 */
const char *Signals::Name(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    return SignalTable[Id].Name;
  else
    return "NoSignal";
};

/**
 * @brief Get a description of a Signal
 *
 * @param Id            The Signal which description we want
 * @return const char*  A description of the Signal or "Not a Signal"
 *                      if the Signal is not known
 */
const char *Signals::Description(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    return SignalTable[Id].Description;
  else
    return "Not a Signal";
};

/**
 * @brief Get the Unit of a Signal
 *
 * @param Id            The Signal which unit we want
 * @return const char*  The Unit as text or an empty string
 *                      if the Signal is not known or has no unit
 */
const char *Signals::Unit(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    return SignalTable[Id].Unit;
  else
    return "";
};

/**
 * @brief Get the SignalType of a Signal
 *
 * @param Id            The Signal which type we want
 * @return SignalType   The SignalType of the Signal or
 *                      NotASignal if the Signal is not known
 */
SignalType Signals::Type(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    return SignalTable[Id].Type;
  else
    return NotASignal;
};

/**
 * @brief Get the Type of a Signal in text form
 *
 * @param Id            The Signal which type we want
 * @return const char*  A textual version of the SignalType
 *                      or "NotASignal" if the Signal is not known
 */
const char *Signals::TypeName(SignalId Id) {
  if ((Id >= 0) && (Id < NoSignal))
    switch (SignalTable[Id].Type) {
      case AnalogIntInput:
        return "AnalogIntInput";
      case AnalogDiffInput:
        return "AnalogDiffInput";
      case AnalogInput:
        return "AnalogInput";
      case AnalogOutput:
        return "AnalogOutput";
      case AnalogRefOutput:
        return "AnalogRefOutput";
      case DigitalInput:
        return "DigitalInput";
      case DigitalOutput:
        return "DigitalOutput";
      case Switch:
        return "Switch";
      case Button:
        return "Button";
      case CpuTemp:
        return "CpuTemp";
      case MappingVariant:
        return "MappingVariant";
      default:
        return "NotASignal";
    }
  else
    return "NotASignal";
};

bool Signals::Active(SignalId Id) {
  if ((Id < NoSignal) && (SignalHandlerTable[Id])) {
    return true;
  }
  return false;
}
