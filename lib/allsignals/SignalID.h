/**
 * @file SignalID.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines SignalID
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#pragma once

#include "allsignaldata/data.h"
#include <Arduino.h>

/**
 * @brief Contains all SignalID's, taht are used for the data arrays.
 * 
 */
enum SignalID : byte
{
#define X(SIGNAL) SIGNAL##SignalID,
    ALL_SIGNALS
#undef X
        LastSignalID
};