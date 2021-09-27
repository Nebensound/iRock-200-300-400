/**
 * @file PinTable.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Table of all Pins
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#include <PinTable.h>

#define Pin(PinId, PinNo, Type, Gain, Offset, Precision, Inverted, Generic, Description) \
    { #PinId, PinNo, Type, Description, Gain, Offset, Precision, Inverted, Generic },
const PinTableRecord PinTable[] = { PinList };
#undef Pin
