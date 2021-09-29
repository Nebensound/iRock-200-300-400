/**
 * @file SettingID.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief 
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#pragma once

#include "data/data.h"
#include <Arduino.h>

enum SettingID : byte
{
#define X(VAR) SettingIDCal##VAR,
    ALL_CAL_SETTINGS
#undef X
        LastSettingID
};