/**
 * @file Signals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Interface of the Signals Library defining all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include <SignalTable.h>

namespace Signals {
  typedef SignalTable_Id SignalId;
  typedef SignalTable_Type SignalType;
  const SignalId FirstSignal = (SignalId)0;

  void Init();
  bool GetDigitalValue(SignalId Id);
  float GetAnalogValue(SignalId Id);
  const char *Name(SignalId Id);
  const char *Unit(SignalId Id);
  SignalType Type(SignalId Id);
  const char *TypeName(SignalId Id);
  const char *Description(SignalId Id);
  inline SignalId NextSignal(SignalId Signal) {
    if (Signal < NoSignal) {
      return (SignalId)(((int)Signal) + 1);
    }
    return NoSignal;
  }
}
