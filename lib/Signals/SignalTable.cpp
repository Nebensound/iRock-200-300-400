/**
 * @file SignalTable.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Table of all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#include <SignalTable.h>

#define Signal(SignalId, Type, Unit, Gain, Offset, InitValue, Smooth, Interval, Calibration, Generic, Description) \
  {#SignalId, Type, Unit, Description, Gain, Offset, InitValue, Smooth, Interval, Calibration, Generic},
const SignalTableRecord SignalTable[] = {SignalList};
#undef Signal
