/**
 * @file Signals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Interface of the Signals Library defining all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include <SignalTable.h>

namespace Signals
{
  typedef SignalTable_Id SignalId;
  typedef SignalTable_Type SignalType;
  const SignalId FirstSignal = (SignalId)0;
  const SignalId LastSignal = NoSignal;

  void Init();
  void ResetSignal(SignalId Id, bool Signal = true, bool Smoothing = true, bool Min = true, bool Max = true);
  bool GetDigitalValue(SignalId Id);
  float GetAnalogValue(SignalId Id, bool Unscaled = false);
  float GetAnalogMin(SignalId Id, bool Unscaled = false);
  float GetAnalogMax(SignalId Id, bool Unscaled = false);
  float GetAnalogLast(SignalId Id, bool Unscaled = false);
  long GetAnalogRaw(SignalId Id);
  void SetAnalogValue(SignalId Id, float Value, bool Unscaled = false);
  void SetAnalogValueRaw(SignalId Id, long Value);
  void SetDigitalValue(SignalId Id, bool Value);
  const char *Name(SignalId Id);
  const char *Unit(SignalId Id);
  SignalType Type(SignalId Id);
  const char *TypeName(SignalId Id);
  const char *Description(SignalId Id);
  bool Active(SignalId Id);
  inline SignalId NextSignal(SignalId Signal)
  {
    if (Signal < LastSignal)
    {
      return (SignalId)(((int)Signal) + 1);
    }
    return NoSignal;
  }
}
