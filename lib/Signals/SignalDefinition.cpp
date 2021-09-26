/**
 * @file SignalDefinition.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Table of all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#include <SignalDefinition.h>

#define Signal(SignalId,Type,Unit,Pin1,PinType1,Pin2,PinType2,Pin3,PinType3,Pin4,PinType4,Pin5,PinType5,ScaleX1,ScaleY1,ScaleX2,ScaleY2,InitValue,Calibration,Description) \
{ #SignalId,Type,Unit,Description,Pin1,PinType1,#Pin1,Pin2,PinType2,#Pin2,Pin3,PinType3,#Pin3,Pin4,PinType4,#Pin4,Pin5,PinType5,#Pin5,ScaleX1,ScaleY1,ScaleX2,ScaleY2,InitValue,Calibration },
const SignalDefinition SignalDefinition_Table[] = { SignalList };
#undef Signal
