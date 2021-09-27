/**
 * @file SignalDefinition.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Table of all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#include <SignalTable.h>

#define Signal(SignalId, Type, Unit, Gain, Offset, Precision, InitValue, Calibration, Generic, Description) \
    { #SignalId, Type, Unit, Description, Gain, Offset, Precision, InitValue, Calibration, Generic },
const SignalTableRecord SignalTable[] = {SignalList};
#undef Signal
