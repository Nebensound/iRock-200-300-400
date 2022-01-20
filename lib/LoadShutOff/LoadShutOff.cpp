#include "LoadShutOff.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "LoadShutOffSignals.h"

struct LoadShutOffSignal
{
    Signals::SignalId id;
    float min;
    float release;
    float min_sw;
    float release_sw;
    bool loadtriggered;
    bool loadswtriggered;
};

bool LoadShutOff::loadtriggered = false;
bool LoadShutOff::loadswtriggered = false;

#define LoadShutOffSignal(SignalID, Min, Release, Min_sw, Release_sw) {(Signals::SignalId)SignalID, Min, Release, Min_sw, Release_sw, false, false},
LoadShutOffSignal LoadShutOffSignals[] = {LoadShutOffSignalList};
#undef LoadShutOffSignal

class LoadShutOffHandler : public Executable
{
    void exec()
    {
        bool currentLoadStatus = LoadShutOff::loadtriggered;
        bool currentLoadswStatus = LoadShutOff::loadswtriggered;
        evaluate();
        if (!(currentLoadStatus == LoadShutOff::loadtriggered))
        {
            loadshutof(LoadShutOff::loadtriggered);
        }
        if (!(currentLoadswStatus == LoadShutOff::loadswtriggered))
        {
            loadswshutof(LoadShutOff::loadswtriggered);
        }
        linkSignals();
    };

    void linkSignals()
    {
        bool statusLoad = Signals::GetDigitalValue(L_discon);
        Signals::SetDigitalValue(L_On, !statusLoad);
        if (statusLoad)
            Signals::SetDigitalValue(Alarm, statusLoad);
        Signals::SetDigitalValue(LED2, !statusLoad);

        bool statusLoadSw = Signals::GetDigitalValue(L_sw_discon);
        Signals::SetDigitalValue(L_sw_On, !statusLoadSw);
        if (statusLoadSw)
            Signals::SetDigitalValue(Alarm, statusLoadSw);
    }

    void loadshutof(bool triggered)
    {
        Signals::SetDigitalValue(L_discon, triggered);
        if (triggered)
        {
            Serial.println(F("Error: LOAD SHUT OFF has been triggered!"));
            for (size_t i = 0; i < (sizeof(LoadShutOffSignals) / sizeof(LoadShutOffSignal)); i++)
            {
                if (LoadShutOffSignals[i].loadtriggered)
                {
                    Serial.print(F("   "));
                    Serial.print(Signals::Name(LoadShutOffSignals[i].id));
                    Serial.print(F(" is lower than "));
                    Serial.print(LoadShutOffSignals[i].min);
                    Serial.println(Signals::Unit(LoadShutOffSignals[i].id));
                }
            }
        }
        else
        {
            Serial.println(F("LOAD SHUT OFF has been released"));
        }
    }

    void loadswshutof(bool triggered)
    {
        Signals::SetDigitalValue(L_sw_discon, triggered);
        if (triggered)
        {
            Serial.println(F("Error: LOAD SWITCHED SHUT OFF has been triggered!"));
            for (size_t i = 0; i < (sizeof(LoadShutOffSignals) / sizeof(LoadShutOffSignal)); i++)
            {
                if (LoadShutOffSignals[i].loadswtriggered)
                {
                    Serial.print(F("   "));
                    Serial.print(Signals::Name(LoadShutOffSignals[i].id));
                    Serial.print(F(" is lower than "));
                    Serial.print(LoadShutOffSignals[i].min_sw);
                    Serial.println(Signals::Unit(LoadShutOffSignals[i].id));
                }
            }
        }
        else
        {
            Serial.println(F("LOAD SWITCHED SHUT OFF has been released"));
        }
    };

    /**
     * @brief evaluates and triggers final shut off
     *
     * @return ErrorCode
     */
    LoadShutOff::ErrorCode evaluate()
    {
        LoadShutOff::ErrorCode error = LoadShutOff::Ok;
        bool loadtriggered = false;
        bool loadswtriggered = false;
        for (size_t i = 0; i < (sizeof(LoadShutOffSignals) / sizeof(LoadShutOffSignal)); i++)
        {
            if (!Signals::Active(LoadShutOffSignals[i].id))
            {
                LoadShutOffSignals[i].loadtriggered = true;
                LoadShutOffSignals[i].loadswtriggered = true;
                error = LoadShutOff::SignalNotDefined; /*
                 Serial.print(F("Error: Signal "));
                 Serial.print(Signals::Name(i.id));
                 Serial.println(F(" is not defined -> LOAD SHUT OFF and LOAD SWITCHED SHUT OFF will be triggered")); */
            }
            if (Signals::GetAnalogValue(LoadShutOffSignals[i].id) < LoadShutOffSignals[i].min)
                LoadShutOffSignals[i].loadtriggered = true;
            if (Signals::GetAnalogValue(LoadShutOffSignals[i].id) > LoadShutOffSignals[i].release)
                LoadShutOffSignals[i].loadtriggered = false;

            if (Signals::GetAnalogValue(LoadShutOffSignals[i].id) < LoadShutOffSignals[i].min_sw)
                LoadShutOffSignals[i].loadswtriggered = true;

            if (Signals::GetAnalogValue(LoadShutOffSignals[i].id) > LoadShutOffSignals[i].release_sw)
                LoadShutOffSignals[i].loadswtriggered = false;
            loadtriggered = (loadtriggered || LoadShutOffSignals[i].loadtriggered);
            loadswtriggered = (loadswtriggered || LoadShutOffSignals[i].loadswtriggered);
        }
        LoadShutOff::loadtriggered = loadtriggered;
        LoadShutOff::loadswtriggered = loadswtriggered;
        return error;
    }
};
static LoadShutOffHandler *LoadShutOffTask = new LoadShutOffHandler();

void LoadShutOff::setup(unsigned int interval)
{
    taskManager.scheduleFixedRate(interval, LoadShutOffTask, TIME_MILLIS, true);
}