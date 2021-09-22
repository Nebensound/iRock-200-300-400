/**
 * @file IOID.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief maked the IOID aviable
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#pragma once

#include "IOdata/data.h"
#include <Arduino.h>

#define VREF_INT_EXTERN 6 // Here a special IOtype is defined. Other exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP

/**
 * @brief the IOID is used for all harware relatetd arrays as index.
 * 
 */
enum IOID : byte
{
#define X(SIGNAL) SIGNAL##IOID,
    ALL_IOS
#undef X
        LastIOID
};