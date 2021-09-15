#ifndef STORESETTINGS_H
#define STORESETTINGS_H
#include "calvalue.h"
#include "EEPROM.h"

#define CAL_VERSION 1
#define CAL_DIGETS 1

#define settingsdata settingsdata##CAL_VERSION

enum settingID : byte
{
    Setting_CAL_AD_Charge,
    Setting_CAL_AD_Load,
    Setting_CAL_AD_Load_sw,
    Setting_CAL_AD_Shunt,
    Setting_CAL_AD_Virtual_Gnd,
    Setting_CAL_MP_Batt_U,
    Setting_CAL_MP_C1,
    Setting_CAL_MP_C2,
    Setting_CAL_MP_C3,
    Setting_CAL_MP_C4,
    Setting_CAL_MP_Charge,
    Setting_CAL_MP_Load_sw_U,
    Setting_CAL_MP_Load_U,
    LastSetting
};

struct settingsdata
{
    unsigned int version = 0;       // version of the stored Data
    struct caldata calsettings[13]; // stores the calibrition data
};

namespace setting
{
    caldata get(                // sets cal setting
        settingID id,        // ID e.g. Setting_CAL_AD_Charge
        byte digets);        // persition
        
    bool set(                // sets cal setting
        caldata calibration, // calibration data
        settingID id,        // ID e.g. Setting_CAL_AD_Charge
        byte digets);        // persition

    bool set(settingsdata settings, byte digets); // set setting
} // namespace settings

#endif // STORESETTINGS_H