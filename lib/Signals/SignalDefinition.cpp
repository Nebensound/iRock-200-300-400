/**
 * @file SignalDefinition.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Table of all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#include <SignalDefinition.h>

#define Signal(SignalId,Type,Unit,Pin,ScaleX1,ScaleY1,ScaleX2,ScaleY2,InitValue,Calibration,Description) \
{ #SignalId, Type, Unit, Description, Pin, ScaleX1, ScaleY1, ScaleX2, ScaleY2, InitValue, Calibration },
const SignalDefinition SignalDefinition_Table[] = { SignalList };
#undef Signal
