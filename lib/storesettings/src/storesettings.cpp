#include "calvalue.h"
#include "EEPROM.h"
#include "storesettings.h"
#include "powint.h"
#include "limits.h"

namespace setting
{
    unsigned int getversion()
    {
        unsigned int version;
        EEPROM.get(0, version);
        return version;
    }

    SETTINGSDATA(CAL_VERSION)
    migrate(settingsdata0 input)
    {
        reset();
        SETTINGSDATA(CAL_VERSION)
        data = get();
        return data;
    }

    SETTINGSDATA(CAL_VERSION)
    migrate(SETTINGSDATA(CAL_VERSION) input)
    {
        return input;
    }

    void write(SETTINGSDATA(CAL_VERSION) data) // function to write settings to EEPROM. CAUTION: settings must have the newes settingsdata-version.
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

    SETTINGSDATA(CAL_VERSION)
    read()
    {
        unsigned int version = getversion();
        switch (version)
        {
        case 0:
        {
            settingsdata0 olddata;
            EEPROM.get(0, olddata);
            SETTINGSDATA(CAL_VERSION)
            data = migrate(olddata);
            return data;
        }
        break;
        case 1:
        {
            settingsdata1 olddata;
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
    void reset() // gives out a settigsdata struct conform with the newes settingsdata-version
    {
        SETTINGSDATA(CAL_VERSION)
        data;
        for (byte i = 0; i < LastSetting; i++)
        {
            data.calsettings[i] = {0, powint10(CAL_DIGETS)};
        }
        write(data);
    }
    bool set(caldata calibration, settingID id, byte digets)
    {
        if (digets > 6 || id >= LastSetting)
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
    caldata get(settingID id, byte digets)
    {
        caldata calibration;
        if (digets > 6 || id >= LastSetting)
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

    SETTINGSDATA(CAL_VERSION)
    get()
    {
        SETTINGSDATA(CAL_VERSION)
        data = read();
        return data;
    }
}
