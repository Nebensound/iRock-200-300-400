/**
 * @file SignalTable.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Table of all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#include <SignalTable.h>

#define Signal(SignalId, Type, Unit, Gain, Offset, InitValue, Smooth, Interval, Calibration, Generic, Description) \
  {#SignalId, (SignalTable_Type)Type, Unit, Description, (float)Gain, (float)Offset, (int)InitValue, min(max((int)Smooth, (int)1), (int)100), max((int)Interval, (int)0), (bool)Calibration, (bool)Generic},
const SignalTableRecord SignalTable[] = {SignalList};
#undef Signal
