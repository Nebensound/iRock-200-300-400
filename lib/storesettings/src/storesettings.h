/**
 * @file storesettings.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief store settings handels storing and reding data from EEPROM
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#pragma once

#define SETTINGSDATA(num) VERSION_STRING(num)
#define VERSION_STRING(num) Settingsdata##num

#define CAL_VERSION 1
#define CAL_DIGETS 4

#include "SettingID.h"
#include <Arduino.h>
#include <EEPROM.h>
#include <IOID.h>
#include <calvalue.h>

struct Settingsdata0
{
    const unsigned int version = 0; // version of the stored Data
};

struct SETTINGSDATA(CAL_VERSION)
{
    const unsigned int version = CAL_VERSION;  // version of the stored Data
    struct Caldata calsettings[LastSettingID]; // stores the calibrition data
};

class Settings
{
private:
    static byte digets;
    unsigned int getversion();
    void write(SETTINGSDATA(CAL_VERSION) data);
    SETTINGSDATA(CAL_VERSION)
    read();
    SETTINGSDATA(CAL_VERSION)
    migrate(Settingsdata0 input);
    SETTINGSDATA(CAL_VERSION)
    migrate(SETTINGSDATA(CAL_VERSION) input);

public:
    Settings();
    ~Settings();
    SettingID getCalSettingID(IOID id);
    Caldata get(IOID id);
    SETTINGSDATA(CAL_VERSION)
    get();
    bool set(Caldata calibration, IOID id);
    void reset();
};

extern Settings settings;