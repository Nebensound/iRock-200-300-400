/**
 * @file Signals.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <math.h>
#include <Mapping.h>
#include <Pins.h>
#include <Scaler.h>
#include <Signals.h>
#include <TaskManagerIO.h>
#include <Smoothed.h>
#include <stm32yyxx_ll_adc.h>

// #define SimulateAD_Shunt 50.0

using namespace Signals;

static int32_t readVref()
{
#ifdef __LL_ADC_CALC_VREFANALOG_VOLTAGE
  return (__LL_ADC_CALC_VREFANALOG_VOLTAGE(analogRead(AVREF), LL_ADC_RESOLUTION_12B));
#else
  return (VREFINT * 4096 / analogRead(AVREF)); // ADC sample to mV
#endif
}

static int32_t readTempSensor()
{
#ifdef __LL_ADC_CALC_TEMPERATURE
  return (__LL_ADC_CALC_TEMPERATURE(readVref(), analogRead(ATEMP), LL_ADC_RESOLUTION_12B));
#elif defined(__LL_ADC_CALC_TEMPERATURE_TYP_PARAMS)
  return (__LL_ADC_CALC_TEMPERATURE_TYP_PARAMS(4300, 1430, 25, readVRef(), analogRead(ATEMP), LL_ADC_RESOLUTION_12B));
#endif
  return 0;
}

static SignalId MapVarSignal = NoSignal;
static unsigned int Variant = 0;

/////////////////////////////////////////////////////////////////////////////
//
// Base Signal Handler
//
class SignalHandler;
static SignalHandler *SignalHandlerTable[NoSignal];
class SignalHandler : public Executable
{
protected:
  SignalId IntSig;
  u_int8_t IntTask;

public:
  SignalHandler(SignalId Id)
  {
    IntSig = Id;
    SignalHandlerTable[Id] = this;
    IntTask = 0;
  }
  virtual void Reset(bool Signal = true, bool init = true, bool Smoothing = true, bool Min = true, bool Max = true)
  {
    return;
  };
  virtual float GetActAnalogValue()
  {
    return 0.0;
  };
  virtual float GetMinAnalogValue()
  {
    return 0.0;
  };
  virtual float GetMaxAnalogValue()
  {
    return 0.0;
  };
  virtual float GetAvgAnalogValue()
  {
    return 0.0;
  };
  virtual long GetRawAnalogValue()
  {
    return 0;
  };
  virtual void SetAnalogValue(float Value)
  {
    return;
  };
  virtual void SetRawAnalogValue(long Value)
  {
    return;
  };
  virtual bool GetDigitalValue()
  {
    return false;
  };
  virtual void SetDigitalValue(bool Value)
  {
    return;
  };
};

/////////////////////////////////////////////////////////////////////////////
//
// Mapping Variant Signal Handler
//
class MappingVariantSignalHandler : public SignalHandler
{
public:
  using SignalHandler::SignalHandler;
  void exec() final
  {
  }
  long GetRawAnalogValue()
  {
    return Variant;
  };
};

/////////////////////////////////////////////////////////////////////////////
//
// Analog Input Signal Handler
//
class AnalogInSignalHandler : public SignalHandler
{
protected:
  float ActValue = 0.0;
  float MinValue = 0.0;
  float MaxValue = 0.0;
  Smoothed<float> Smooth;
  virtual void ReadValue()
  {
    switch (SignalTable[IntSig].Type)
    {
    case CpuTemp:
      ActValue = readTempSensor();
      break;
    case AnalogIntInput:
      ActValue = ((float)(readVref()) / 1000.0);
      break;
    default:
#ifdef SimulateAD_Shunt
      if (IntSig == AD_Shunt)
      {
        ActValue = SimulateAD_Shunt;
      }
      else
      {
        ActValue = Pins::ReadAnalog(Mapping::GetPin(IntSig, 0));
      }
#else
      ActValue = Pins::ReadAnalog(Mapping::GetPin(IntSig, 0));
#endif
      break;
    }
    MinValue = (ActValue < MinValue) ? ActValue : MinValue;
    MaxValue = (MaxValue < ActValue) ? ActValue : MaxValue;
    Smooth.add(ActValue);
  }

public:
  AnalogInSignalHandler(SignalId Id) : SignalHandler(Id)
  {
    if (SignalTable[Id].Interval)
    {
      IntTask = taskManager.scheduleFixedRate(max(abs((int)SignalTable[Id].Interval), 10), this, TIME_MILLIS, true);
    }
    Smooth.begin(SMOOTHED_EXPONENTIAL, SignalTable[Id].Smooth);
    Reset();
  }
  void exec() final
  {
    ReadValue();
  }
  void Reset(bool Signal = true, bool init = true, bool Smoothing = true, bool Min = true, bool Max = true)
  {
    if (Smoothing)
      Smooth.clear();
    if (Signal)
      ReadValue();
    if (Min)
      MinValue = ActValue;
    if (Max)
      MaxValue = ActValue;
  }
  float GetActAnalogValue()
  {
    if (SignalTable[IntSig].Interval == 0)
    {
      ReadValue();
    }
    return ActValue;
  }
  float GetMinAnalogValue()
  {
    if (SignalTable[IntSig].Interval == 0)
    {
      ReadValue();
    }
    return MinValue;
  }
  float GetMaxAnalogValue()
  {
    if (SignalTable[IntSig].Interval == 0)
    {
      ReadValue();
    }
    return MaxValue;
  }
  float GetAvgAnalogValue()
  {
    if (SignalTable[IntSig].Interval == 0)
    {
      ReadValue();
    }
    return Smooth.get();
  }
  long GetRawAnalogValue()
  {
    switch (SignalTable[IntSig].Type)
    {
    case CpuTemp:
      return readTempSensor();
    default:
      return Pins::ReadAnalogRaw(Mapping::GetPin(IntSig, 0));
    }
  }
  void SetValue(float Value)
  {
    if (SignalTable[IntSig].Type == AnalogOutput)
    {
      ActValue = Value;
      Pins::WriteAnalog(Mapping::GetPin(IntSig, 0), Value);
      MinValue = (ActValue < MinValue) ? ActValue : MinValue;
      MaxValue = (MaxValue < ActValue) ? ActValue : MaxValue;
      Smooth.add(ActValue);
    }
  }
  void SetRawValue(long Value)
  {
    return Pins::WriteAnalogRaw(Mapping::GetPin(IntSig, 0), Value);
  }
};

/////////////////////////////////////////////////////////////////////////////
//
// Analog Diff Input Signal Handler
//
class AnalogDiffSignalHandler : public AnalogInSignalHandler
{
protected:
  void ReadValue()
  {
    ActValue = Pins::ReadAnalog(Mapping::GetPin(IntSig, 0)) - Pins::ReadAnalog(Mapping::GetPin(IntSig, 1));
    MinValue = (ActValue < MinValue) ? ActValue : MinValue;
    MaxValue = (MaxValue < ActValue) ? ActValue : MaxValue;
    Smooth.add(ActValue);
  }

public:
  using AnalogInSignalHandler::AnalogInSignalHandler;
};

/////////////////////////////////////////////////////////////////////////////
//
// Digital Input and Output Signal Handler
//
class DigitalSignalHandler : public SignalHandler
{
  bool ActValue = false;
  void ReadValue()
  {
    switch (SignalTable[IntSig].Type)
    {
    case DigitalInput:
      ActValue = Pins::ReadDigital(Mapping::GetPin(IntSig, 0));
      break;

    default:
      break;
    }
  }

public:
  DigitalSignalHandler(SignalId Id) : SignalHandler(Id)
  {
    if (SignalTable[Id].Interval)
    {
      IntTask = taskManager.scheduleFixedRate(max(abs((int)SignalTable[Id].Interval), 10), this, TIME_MILLIS, true);
    }
    Reset();
  }
  void exec() final
  {
    ReadValue();
  }
  void Reset(bool Signal = true, bool init = true, bool Smoothing = true, bool Min = true, bool Max = true)
  {
    if (init)
      ActValue = SignalTable[IntSig].InitValue;
    if (Signal)
    {
      SetDigitalValue(ActValue);
      ReadValue();
    }
  }
  bool GetDigitalValue()
  {
    return ActValue;
  }
  void SetDigitalValue(bool Value)
  {
    if (SignalTable[IntSig].Type == DigitalInput)
    {
      return;
    }
    ActValue = Value;
    for (size_t i = 0; i < Mapping::NoOfPins(IntSig); i++)
    {
      Pins::WriteDigital(Mapping::GetPin(IntSig, i), ActValue);
    }
  }
};

/////////////////////////////////////////////////////////////////////////////
//
// Digital Button Signal Handler
//
class DigitalButtonSignalHandler : public SignalHandler
{
  bool ActValue = false;
  bool LastValue[MaxPinsPerSignal];
  bool CurrentValue[MaxPinsPerSignal];
  void ReadValue()
  {
    if (SignalTable[IntSig].Type == Button)
    {
      for (size_t i = 0; i < Mapping::NoOfPins(IntSig); i++)
      {
        LastValue[i] = CurrentValue[i];
        CurrentValue[i] = Pins::ReadDigital(Mapping::GetPin(IntSig, i));
        if (LastValue[i] == true && LastValue[i] != CurrentValue[i])
        {
          ActValue = !ActValue;
        }
      }
    }
    if (SignalTable[IntSig].Type == Switch)
    {
      for (size_t i = 0; i < Mapping::NoOfPins(IntSig); i++)
      {
        LastValue[i] = CurrentValue[i];
        CurrentValue[i] = Pins::ReadDigital(Mapping::GetPin(IntSig, i));
        if (LastValue[i] != CurrentValue[i])
        {
          ActValue = !ActValue;
        }
      }
    }
  }

public:
  DigitalButtonSignalHandler(SignalId Id) : SignalHandler(Id)
  {
    Reset();
    if (SignalTable[Id].Interval)
    {
      IntTask = taskManager.scheduleFixedRate(max(abs((int)SignalTable[Id].Interval), 10), this, TIME_MILLIS, true);
    }
  }
  void exec() final
  {
    ReadValue();
  }
  void Reset(bool Signal = true, bool init = true, bool Smoothing = true, bool Min = true, bool Max = true)
  {
    if (Signal)
    {
      for (size_t i = 0; i < MaxPinsPerSignal; i++)
      {
        LastValue[i] = false;
        CurrentValue[i] = false;
      }
      for (size_t i = 0; i < Mapping::NoOfPins(IntSig); i++)
      {
        LastValue[i] = Pins::ReadDigital(Mapping::GetPin(IntSig, i));
        CurrentValue[i] = Pins::ReadDigital(Mapping::GetPin(IntSig, i));
      }
    }
    if (init)
      ActValue = (bool)SignalTable[IntSig].InitValue;
  }

  bool GetDigitalValue()
  {
    return ActValue;
  }

  void SetDigitalValue(bool Value)
  {
    return;
  }
};

/////////////////////////////////////////////////////////////////////////////
//
// Digital Relay Signal Handler
//
class DigitalRelaySignalHandler : public SignalHandler
{
  bool Pending = false;
  bool PendingValue;
  bool ActValue;
  bool NextValue;

public:
  DigitalRelaySignalHandler(SignalId Id) : SignalHandler(Id)
  {
    Reset();
  }
  void exec() final
  {
    if (Pending)
    {
      Pins::WriteDigital(Mapping::GetPin(IntSig, 0), false);
      Pins::WriteDigital(Mapping::GetPin(IntSig, 1), false);
      ActValue = PendingValue;
      Pending = false;
      if (ActValue != NextValue)
      {
        SetDigitalValue(NextValue);
      }
    }
  }
  void Reset(bool Signal = true, bool init = true, bool Smoothing = true, bool Min = true, bool Max = true)
  {
    while (Pending)
    {
      taskManager.yieldForMicros(10);
    }
    if (init)
      ActValue = (SignalTable[IntSig].InitValue == 0);
    if (Signal)
      SetDigitalValue(SignalTable[IntSig].InitValue);
  }
  bool GetDigitalValue()
  {
    return ActValue;
  }
  void SetDigitalValue(bool Value)
  {
    NextValue = Value;
    if (!Pending)
    {
      if (ActValue != NextValue)
      {
        PendingValue = NextValue;
        unsigned int On = NextValue ? 0 : 1;
        unsigned int Off = NextValue ? 1 : 0;
        Pins::WriteDigital(Mapping::GetPin(IntSig, Off), false);
        Pins::WriteDigital(Mapping::GetPin(IntSig, On), true);
        Pending = true;
        IntTask = taskManager.scheduleOnce(max(abs((int)SignalTable[IntSig].Interval), 10), this, TIME_MILLIS, false);
      }
    }
  }
};

/////////////////////////////////////////////////////////////////////////////
//
static void ConfigSignal(SignalId Id)
{
  if (Id >= NoSignal)
  {
    return;
  }
  if ((Mapping::NoOfPins(Id) <= 0) &&
      (SignalTable[Id].Type != CpuTemp) &&
      (SignalTable[Id].Type != AnalogIntInput))
  {
    return;
  }
  switch (SignalTable[Id].Type)
  {
  case AnalogIntInput:
  case AnalogInput:
  case I2CTemp:
  case CpuTemp:
    new AnalogInSignalHandler(Id);
    break;
  case AnalogDiffInput:
    new AnalogDiffSignalHandler(Id);
    break;
  case AnalogOutput:
  case AnalogRefOutput:
    ////////
    break;
  case DigitalOutput:
  case DigitalInput:
    new DigitalSignalHandler(Id);
    break;
  case DigitalRelay:
    new DigitalRelaySignalHandler(Id);
    break;
  case Switch:
  case Button:
    new DigitalButtonSignalHandler(Id);
    break;
  case MappingVariant:
    new MappingVariantSignalHandler(Id);
    break;
  }
}

/**
 * @brief Initialise the Signals Module>
 *
 */
void Signals::Init()
{
  for (SignalId n = FirstSignal; n < NoSignal; n = NextSignal(n))
  {
    SignalHandlerTable[n] = NULL;
  }
  Pins::Init();
  Mapping::Init();
  Mapping::SwitchMap(0);

  // Search the MapVar Signal
  //
  MapVarSignal = FirstSignal;
  while ((MapVarSignal != NoSignal) && (Type(MapVarSignal) != MappingVariant))
  {
    MapVarSignal = NextSignal(MapVarSignal);
  }

  // MapVar Signal found read the Dip-Switches and switch
  // to the configured Variant
  //
  if (MapVarSignal != NoSignal)
  {
    byte Switches = Mapping::NoOfPins(MapVarSignal);
    if (Switches > 0)
    {
      Variant = 0;
      for (unsigned int n = 0; n < Switches; n++)
      {
        Variant = Variant << 1;
        if (Pins::ReadDigital(Mapping::GetPin(MapVarSignal, n)))
        {
          Variant += 1;
        }
      }
    }
    else
    {
      Variant = SignalTable[MapVarSignal].InitValue;
    }
    if (Variant > Mapping::MaxVariants)
    {
      Variant = 0;
    }
    Mapping::SwitchMap(Variant);
  }

  // Configure the Signals
  //
  for (SignalId Id = FirstSignal; Id < NoSignal; Id = NextSignal(Id))
  {
    ConfigSignal(Id);
  }
}

void Signals::ResetSignal(SignalId Id, bool Signal, bool Smoothing, bool Min, bool Max)
{
  if (!Active(Id))
  {
    return;
  }
  SignalHandlerTable[Id]->Reset(Signal, Smoothing, Min, Max);
}

bool Signals::GetDigitalValue(SignalId Id)
{
  if (!Active(Id))
  {
    return false;
  }
  return SignalHandlerTable[Id]->GetDigitalValue();
}

float Signals::GetAnalogValue(SignalId Id, bool Unscaled)
{
  if (!Active(Id))
  {
    return NAN;
  }
  if (Unscaled)
  {
    return SignalHandlerTable[Id]->GetAvgAnalogValue();
  }
  return Scale::Scale(SignalHandlerTable[Id]->GetAvgAnalogValue(), SignalTable[Id].Gain, SignalTable[Id].Offset);
}

float Signals::GetAnalogMin(SignalId Id, bool Unscaled)
{
  if (!Active(Id))
  {
    return NAN;
  }
  if (Unscaled)
  {
    return SignalHandlerTable[Id]->GetMinAnalogValue();
  }
  return Scale::Scale(SignalHandlerTable[Id]->GetMinAnalogValue(), SignalTable[Id].Gain, SignalTable[Id].Offset);
}

float Signals::GetAnalogMax(SignalId Id, bool Unscaled)
{
  if (!Active(Id))
  {
    return NAN;
  }
  if (Unscaled)
  {
    return SignalHandlerTable[Id]->GetMaxAnalogValue();
  }
  return Scale::Scale(SignalHandlerTable[Id]->GetMaxAnalogValue(), SignalTable[Id].Gain, SignalTable[Id].Offset);
}

float Signals::GetAnalogLast(SignalId Id, bool Unscaled)
{
  if (!Active(Id))
  {
    return NAN;
  }
  if (Unscaled)
  {
    return SignalHandlerTable[Id]->GetActAnalogValue();
  }
  return Scale::Scale(SignalHandlerTable[Id]->GetActAnalogValue(), SignalTable[Id].Gain, SignalTable[Id].Offset);
}

long Signals::GetAnalogRaw(SignalId Id)
{
  if (!Active(Id))
  {
    return 0;
  }
  return SignalHandlerTable[Id]->GetRawAnalogValue();
}

void Signals::SetAnalogValue(SignalId Id, float Value, bool Unscaled)
{
  if (!Active(Id))
  {
    return;
  }
  if (Unscaled)
  {
    SignalHandlerTable[Id]->SetAnalogValue(Value);
  }
  else
  {
    SignalHandlerTable[Id]->SetAnalogValue(Scale::ScaleBack(Value, SignalTable[Id].Gain, SignalTable[Id].Offset));
  }
}

void Signals::SetAnalogValueRaw(SignalId Id, long Value)
{
  if (!Active(Id))
  {
    return;
  }
  SignalHandlerTable[Id]->SetRawAnalogValue(Value);
}

void Signals::SetDigitalValue(SignalId Id, bool Value)
{
  if (!Active(Id))
  {
    return;
  }
  SignalHandlerTable[Id]->SetDigitalValue(Value);
}

/**
 * @brief Get the name of a Signal
 *
 * @param Id            The Signal which name we want
 * @return const char*  The name of the Signal or "NoSignal" if
 *                      the Signal is not known
 */
const char *Signals::Name(SignalId Id)
{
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
const char *Signals::Description(SignalId Id)
{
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
const char *Signals::Unit(SignalId Id)
{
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
SignalType Signals::Type(SignalId Id)
{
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
const char *Signals::TypeName(SignalId Id)
{
  if ((Id >= 0) && (Id < NoSignal))
    switch (SignalTable[Id].Type)
    {
    case AnalogIntInput:
      return "AnalogIntInput";
    case AnalogDiffInput:
      return "AnalogDiffInput";
    case I2CTemp:
      return "I2CTemp";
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
    case DigitalRelay:
      return "DigitalRelay";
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

bool Signals::Active(SignalId Id)
{
  if ((Id < NoSignal) && (SignalHandlerTable[Id]))
  {
    return true;
  }
  return false;
}
