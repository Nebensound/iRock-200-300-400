/**
 * @file storesettings.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief store settings handels storing and reding data from EEPROM
 * @version 0.1
 * @date 21.09.2021
 * 
 * Copyright (c) Nebensound GmbH 2021
 * 
 */

#include <EEPROM.h>
#include "storesettings.h"
#include <calvalue.h>
#include <powint.h>
#include <limits.h>
#include <IO.h>

Settings settings;

/**
 * @brief Multidimenzional Array that contains all relevant SettingID in the following order: Cal
 * 
 */
SettingID IOIDtoSettingIDs[LastSettingID] = {
#define X(VAR) {(SettingID)0},
    ALL_CAL_SETTINGS
#undef X
};

/**
 * @brief Get the CalSettingID 
 * 
 * @param id IOID
 * @return CalSettingID 
 */
SettingID Settings::getCalSettingID(IOID id)
{
    if (id >= LastIOID)
        return LastSettingID;
    return IOIDtoSettingIDs[id];
}

/**
 * @brief Construct a new Settings:: Settings object
 * 
 * @param digets 
 */
Settings::Settings()
{
}

/**
 * @brief Destroy the Settings:: Settings object
 * 
 */
Settings::~Settings()
{
}

/**
 * @brief gives out the version of the stored settings
 * 
 * @return unsigned int 
 */
unsigned int Settings::getversion()
{
    unsigned int version;
    EEPROM.get(0, version);
    return version;
}

/**
 * @brief get cal setting returnes max and min values if combination of digets and value are to high
 * 
 * @param id ID e.g. SettingIDCalAD_Charge
 * @return Caldata 
 */
Caldata Settings::get(IOID id)
{
    Caldata calibration;
    if (digets > 6 || id >= LastIOID)
    {
        calibration.factor = INT_MAX;
        calibration.offset = UINT_MAX;
        return calibration;
    }
    SETTINGSDATA(CAL_VERSION)
    data = read();
    calibration = data.calsettings[id];
    int64_t factor;
    uint64_t offset;
    int digetdifference = digets - CAL_DIGETS;
    if (digetdifference < 0)
    {
        factor = calibration.factor;
        factor = factor / powint10(abs(digetdifference));
        offset = calibration.offset;
        offset = offset / powint10(abs(digetdifference));
    }
    else
    {
        factor = calibration.factor;
        factor = factor * powint10(digetdifference);
        offset = calibration.offset;
        offset = offset * powint10(digetdifference);
    }
    if (offset >= UINT_MAX)
    {
        calibration.offset = UINT_MAX;
    }
    else
    {
        calibration.offset = (unsigned int)offset;
    }

    if (factor <= INT_MIN)
    {
        calibration.factor = INT_MIN;
    }
    else if (factor >= INT_MAX)
    {
        calibration.factor = INT_MAX;
    }
    else
    {
        calibration.factor = (int)factor;
    }

    return calibration;
}

/**
 * @brief get raw settingsdata
 * 
 * @return current settings
 */
SETTINGSDATA(CAL_VERSION)
Settings::get()
{
    SETTINGSDATA(CAL_VERSION)
    data = read();
    return data;
}

/**
 * @brief migrade the settings data from V0 to current. CAUTION: will allway result in reset.
 * 
 * @param input settingsdata V0
 * @return current settings
 */
SETTINGSDATA(CAL_VERSION)
Settings::migrate(Settingsdata0 input)
{
    reset();
    SETTINGSDATA(CAL_VERSION)
    data = get();
    return data;
}

/**
 * @brief migrade the settings data from current to current
 * 
 * @param input settingsdata current
 * @return current settings
 */
SETTINGSDATA(CAL_VERSION)
Settings::migrate(SETTINGSDATA(CAL_VERSION) input)
{
    return input;
}

/**
 * @brief function to write settings to EEPROM.
 * 
 * @param data settings CAUTION: settings must have the newes settingsdata-version.
 * 
 */
void Settings::write(SETTINGSDATA(CAL_VERSION) data)
{
    switch (data.version)
    {
    case CAL_VERSION:
        EEPROM.put(0, data);
        break;
    default:
        EEPROM.put(0, migrate(data));
        break;
    }
}

/**
 * @brief read settings file form EEPROM
 * 
 * @return current Settingsdata
 */
SETTINGSDATA(CAL_VERSION)
Settings::read()
{
    unsigned int version = getversion();
    switch (version)
    {
    case 0:
    {
        Settingsdata0 olddata;
        EEPROM.get(0, olddata);
        SETTINGSDATA(CAL_VERSION)
        data = migrate(olddata);
        return data;
    }
    break;
    case 1:
    {
        Settingsdata1 olddata;
        EEPROM.get(0, olddata);
        SETTINGSDATA(CAL_VERSION)
        data = migrate(olddata);
        return data;
    }
    break;
    default:
    {
        SETTINGSDATA(CAL_VERSION)
        data = {UINT_MAX};
        return data;
    }
    break;
    }
}

/**
 * @brief CAUTION: resets all settings
 * 
 */
void Settings::reset() // gives out a settigsdata struct conform with the newes settingsdata-version
{
    SETTINGSDATA(CAL_VERSION)
    data;
    for (byte i = 0; i < LastSettingID; i++)
    {
        data.calsettings[i] = {0, powint10(CAL_DIGETS)};
    }
    write(data);
}

/**
 * @brief sets cal setting returnes false on error
 * 
 * @param calibration calibration data
 * @param id ID e.g. SettingIDCalAD_Charge
 * @param digets persition
 * @return bool 
 */
bool Settings::set(Caldata calibration, IOID id)
{
    SettingID newid = getCalSettingID(id);
    if (digets > 6 || newid >= LastSettingID)
    {
        return false;
    }
    int digetdifference = CAL_DIGETS - digets;
    int64_t factor;
    uint64_t offset;
    if (digetdifference < 0)
    {
        factor = calibration.factor;
        factor = factor / powint10(abs(digetdifference));
        offset = calibration.offset;
        offset = offset / powint10(abs(digetdifference));
    }
    else
    {
        factor = calibration.factor;
        factor = factor * powint10(digetdifference);
        offset = calibration.offset;
        offset = offset * powint10(digetdifference);
    }
    if (offset >= UINT_MAX || factor <= INT_MIN || factor >= INT_MAX)
    {
        return false;
    }
    else
    {
        SETTINGSDATA(CAL_VERSION)
        data = read();
        data.calsettings[id].factor = (int)factor;
        data.calsettings[id].offset = (unsigned int)offset;
        write(data);
        return true;
    }
}
