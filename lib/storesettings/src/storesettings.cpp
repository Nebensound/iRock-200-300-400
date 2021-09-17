#include "calvalue.h"
#include "EEPROM.h"
#include "storesettings.h"
#include "powint.h"

namespace setting
{
    settingsdata reset() // gives out a settigsdata struct conform with the newes settingsdata-version
    {
        settingsdata data;
        data.version = CAL_VERSION;
        for (byte i = 0; i < LastSetting; i++)
        {
            data.calsettings[i] = {0, powint10(CAL_DIGETS)};
        }
        return data;
    }

    void write(settingsdata data) // function to write settings to EEPROM. CAUTION: settings must have the newes settingsdata-version.
    {
        switch (data.version)
        {
        case CAL_VERSION:
            EEPROM.put(0, data);
            break;
        default:
            break;
        }
    }
    
    settingsdata read()
    {
        unsigned int version;
        EEPROM.get(0, version);
        switch (version)
        {
        case 1:
        settingsdata1 data;
        EEPROM.get(0, data);
            break;
        default:
            return {};
            break;
        }
        switch (version)
        {
        case CAL_VERSION:
            switch (data.version)
            {
            case CAL_VERSION:
                return data;
                break;
            default:
                data = reset(CAL_VERSION);
                return data;
                break;
            }
            break;
        case 0:
        default:
            data = reset(CAL_VERSION);
            return data;
            break;
        }
    }

    bool set(caldata calibration, settingID id)
    {
        settingsdata data;
        data = read(CAL_VERSION);
    }
    bool set(settingsdata settings, settingID id) {}
}
