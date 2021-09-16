#include "calvalue.h"
#include "EEPROM.h"
#include "storesettings.h"
#include "powint.h"

namespace setting
{
    void write(SETTINGSDATA(CAL_VERSION) data) // function to write settings to EEPROM. CAUTION: settings must have the newes settingsdata-version.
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

    SETTINGSDATA(CAL_VERSION)
    read()
    {
        unsigned int version;
        EEPROM.get(0, version);
        switch (version)
        {
        case 1:
        {
            settingsdata1 data;
            EEPROM.get(0, data);
            switch (data.version)
            {
            case 1:
                return data;
                break;

            default:
                break;
            }
        }
        break;
        default:
            break;
        }
        SETTINGSDATA(CAL_VERSION)
        data;
        return data;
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
    void set(caldata calibration, settingID id, byte digets)
    {

        short digetdifference = CAL_DIGETS - digets;
        if (digetdifference < 0)
        {
            calibration.factor = calibration.factor / powint10(abs(digetdifference));
            calibration.offset = calibration.offset / powint10(abs(digetdifference));
        }
        else if (digetdifference > 0)
        {
            calibration.factor = calibration.factor * powint10(abs(digetdifference));
            calibration.offset = calibration.offset * powint10(abs(digetdifference));
        }
        SETTINGSDATA(CAL_VERSION)
        data = read();
        data.calsettings[id] = calibration;
        write(data);
    }
    caldata get(settingID id, byte digets)
    {
        SETTINGSDATA(CAL_VERSION)
        data = read();
        caldata calibration = data.calsettings[id];
        short digetdifference = CAL_DIGETS - digets;
        if (digetdifference < 0)
        {
            calibration.factor = calibration.factor / powint10(abs(digetdifference));
            calibration.offset = calibration.offset / powint10(abs(digetdifference));
        }
        else if (digetdifference > 0)
        {
            calibration.factor = calibration.factor * powint10(abs(digetdifference));
            calibration.offset = calibration.offset * powint10(abs(digetdifference));
        }
        return calibration;
    }
}
