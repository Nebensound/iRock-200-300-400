#ifndef STORESETTINGS_H
#define STORESETTINGS_H
#include "signaldef.h"
#include "calvalue.h"
#include "Arduino.h"
#include "EEPROM.h"

#define SETTINGSDATA(num) VERSION_STRING(num)
#define VERSION_STRING(num) settingsdata##num

#define CAL_VERSION 1
#define CAL_DIGETS 4

enum settingID : byte
{
#define X(SIGNAL) Setting_CAL_##SIGNAL,
    IOS_cal
#undef X
        LastSetting
};

struct settingsdata0
{
    const unsigned int version = 0; // version of the stored Data
};

struct SETTINGSDATA(CAL_VERSION)
{
    const unsigned int version = CAL_VERSION; // version of the stored Data
    struct caldata calsettings[LastSetting];           // stores the calibrition data
};

namespace setting
{
    caldata get(      // get cal setting returnes max and min values if combination of digets and value are to high
        settingID id, // ID e.g. Setting_CAL_AD_Charge
        byte digets); // persition

    SETTINGSDATA(CAL_VERSION)
    get(); // get raw settingsdata

    bool set(                // sets cal setting returnes false on error
        caldata calibration, // calibration data
        settingID id,        // ID e.g. Setting_CAL_AD_Charge
        byte digets);        // persition

    void reset(); // CAUTION resets all settings

    SETTINGSDATA(CAL_VERSION)
    migrate(settingsdata0 input); // migrate settings version 0 to 1. CAUTION will allway result in reset.
    SETTINGSDATA(CAL_VERSION)
    migrate(SETTINGSDATA(CAL_VERSION) input); // migrate settings version 1 to 1

} // namespace settings

#endif // STORESETTINGS_H