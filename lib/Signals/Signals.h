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

  void Init();
  const char *Name(SignalId Id);
  const char *Description(SignalId Id);
  const char *Unit(SignalId Id);
  SignalType Type(SignalId Id);
  const char *TypeName(SignalId Id);
}
