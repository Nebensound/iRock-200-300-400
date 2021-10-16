/**
 * @file Signals.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include <Mapping.h>
#include <Pins.h>
#include <Signals.h>
#include <TaskManagerIO.h>
using namespace Signals;

static SignalId MapVarSignal = NoSignal;
static unsigned int Variant = 1;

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
public:
  using SignalHandler::SignalHandler;
  void exec() final {
    ActValue = Pins::ReadAnalog(Mapping::GetPin(IntSig, 0));
    Serial.print("Signal: ");
    Serial.print(Name(IntSig));
    Serial.print(": ");
    for (unsigned int n = 0; n < Mapping::NoOfPins(IntSig); n++) {
      float Value = Pins::ReadAnalog(Mapping::GetPin(IntSig, n));
      long RawValue = Pins::ReadAnalogRaw(Mapping::GetPin(IntSig, n));
      Serial.print(Pins::Name(Mapping::GetPin(IntSig, n)));
      Serial.print("=");
      Serial.print(Value, 4);
      Serial.print("/");
      Serial.print(RawValue);
      Serial.print("    ");
    }
    Serial.println();
  }
  float GetActValue() {
    return ActValue;
  }
};

class DigitalSignalHandler : public SignalHandler {
  bool ActValue = false;
public:
  using SignalHandler::SignalHandler;
  void exec() final {
    ActValue = Pins::ReadDigital(Mapping::GetPin(IntSig, 0));
    Serial.print("Signal: ");
    Serial.print(Name(IntSig));
    Serial.print(": ");
    for (unsigned int n = 0; n < Mapping::NoOfPins(IntSig); n++) {
      bool Value = Pins::ReadDigital(Mapping::GetPin(IntSig, n));
      Serial.print(Pins::Name(Mapping::GetPin(IntSig, n)));
      Serial.print("=");
      Serial.print(Value);
      Serial.print("    ");
    }
    Serial.println();
  }
  bool GetActValue() {
    return ActValue;
  }
};

static void ConfigSignal(SignalId Id) {
  if (Id >= NoSignal) {
    return;
  }
  if (Mapping::NoOfPins(Id) <= 0) {
    return;
  }
  long Int = SignalTable[Id].Interval;
  long AbsInt = (abs(Int) > 10) ? abs(Int) : 10;
  SignalHandler *SigHandler = NULL;
  if (Int) {
    switch (SignalTable[Id].Type) {
      case AnalogInput:
        SigHandler = new AnalogSignalHandler(Id);
        break;
      case DigitalInput:
        SigHandler = new DigitalSignalHandler(Id);
        break;
    }
  }
  if (SigHandler) {
    SigHandler->SetTask(taskManager.scheduleFixedRate(AbsInt, SigHandler, TIME_MILLIS, true));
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
  for (byte n = 0; n < NoSignal; n++) {
    SignalHandlerTable[n] = NULL;
  }
  Pins::Init();
  Mapping::Init();
  Mapping::SwitchMap(1);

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
      for (unsigned int n = 0; n < Mapping::NoOfPins(MapVarSignal); n++) {
        Variant << 1;
        if (Pins::ReadDigital(Mapping::GetPin(MapVarSignal, n))) {
          Variant += 1;
        }
      }
    } else {
      Variant = SignalTable[MapVarSignal].InitValue;
    }
    if (Variant > Mapping::MaxVariants) {
      Variant = 1;
    }
    Mapping::SwitchMap(Variant);
  }

  // Configure the Signals
  //
  for (SignalId Id = FirstSignal; Id < NoSignal; Id = NextSignal(Id)) {
    ConfigSignal(Id);
  }
}

bool Signals::GetDigitalValue(SignalId Id) {
  if ((Id >= NoSignal) || (SignalTable[Id].Type != DigitalInput)) {
    return NAN;
  }
  DigitalSignalHandler *SigHandler = static_cast<DigitalSignalHandler*>(SignalHandlerTable[Id]);
  return SigHandler->GetActValue();
}

float Signals::GetAnalogValue(SignalId Id) {
  if ((Id >= NoSignal) || (SignalTable[Id].Type != AnalogInput)) {
    return NAN;
  }
  AnalogSignalHandler *SigHandler = static_cast<AnalogSignalHandler*>(SignalHandlerTable[Id]);
  return SigHandler->GetActValue();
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
      case AnalogInput:
        return "AnalogInput";
      case AnalogOutput:
        return "AnalogOutput";
      case DigitalInput:
        return "DigitalInput";
      case DigitalOutput:
        return "DigitalOutput";
      case Switch:
        return "Switch";
      case Button:
        return "Button";
      default:
        return "NotASignal";
    }
  else
    return "NotASignal";
};
