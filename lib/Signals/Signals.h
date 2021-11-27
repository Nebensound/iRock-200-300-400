/**
 * @file Signals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Interface of the Signals Library defining all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include <FixedPointsCommon.h>
#include <SignalTable.h>

namespace Signals {
  typedef SignalTable_Id SignalId;
  typedef SignalTable_Type SignalType;
  const SignalId FirstSignal = (SignalId)0;
  const SignalId LastSignal = NoSignal;

  void Init();
  void ResetSignal(SignalId Id);
  bool GetDigitalValue(SignalId Id);
  SQ15x16 GetAnalogValue(SignalId Id, bool Unscaled = false);
  SQ15x16 GetAnalogMin(SignalId Id, bool Unscaled = false);
  SQ15x16 GetAnalogMax(SignalId Id, bool Unscaled = false);
  SQ15x16 GetAnalogLast(SignalId Id, bool Unscaled = false);
  int GetAnalogRaw(SignalId Id);
  void SetAnalogValue(SignalId Id, SQ15x16 Value, bool Unscaled = false);
  void SetAnalogValueRaw(SignalId Id, int Value);
  void SetDigitalValue(SignalId Id, bool Value);
  const char *Name(SignalId Id);
  const char *Unit(SignalId Id);
  SignalType Type(SignalId Id);
  const char *TypeName(SignalId Id);
  const char *Description(SignalId Id);
  bool Active(SignalId Id);
  inline SignalId NextSignal(SignalId Signal) {
    if (Signal < LastSignal) {
      return (SignalId)(((int)Signal) + 1);
    }
    return NoSignal;
  }
}
