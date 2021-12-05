#include "LoadShutOf.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "LoadShutOfSignals.h"

struct LoadShutOfSignal
{
    Signals::SignalId id;
    float min;
    float release;
    float min_sw;
    float release_sw;
    bool loadtriggered;
    bool loadswtriggered;
};

bool LoadShutOf::loadtriggered = false;
bool LoadShutOf::loadswtriggered = false;

#define LoadShutOfSignal(SignalID, Min, Release, Min_sw, Release_sw) {(Signals::SignalId)SignalID, Min, Release, Min_sw, Release_sw, false, false},
LoadShutOfSignal LoadShutOfSignals[] = {LoadShutOfSignalList};
#undef LoadShutOfSignal

class LoadShutOfHandler : public Executable
{
    void exec()
    {
        bool currentLoadStatus = LoadShutOf::loadtriggered;
        bool currentLoadswStatus = LoadShutOf::loadswtriggered;
        evaluate();
        if (!(currentLoadStatus == LoadShutOf::loadtriggered))
        {
            loadshutof(LoadShutOf::loadtriggered);
        }
        if (!(currentLoadswStatus == LoadShutOf::loadswtriggered))
        {
            loadswshutof(LoadShutOf::loadswtriggered);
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
            Serial.println(F("Error: LOAD SHUT OF has been triggered!"));
            for (size_t i = 0; i < (sizeof(LoadShutOfSignals) / sizeof(LoadShutOfSignal)); i++)
            {
                if (LoadShutOfSignals[i].loadtriggered)
                {
                    Serial.print(F("   "));
                    Serial.print(Signals::Name(LoadShutOfSignals[i].id));
                    Serial.print(F(" is lower than "));
                    Serial.print(LoadShutOfSignals[i].min);
                    Serial.println(Signals::Unit(LoadShutOfSignals[i].id));
                }
            }
        }
        else
        {
            Serial.println(F("LOAD SHUT OF has been released"));
        }
    }

    void loadswshutof(bool triggered)
    {
        Signals::SetDigitalValue(L_sw_discon, triggered);
        if (triggered)
        {
            Serial.println(F("Error: LOAD SWITCHED SHUT OF has been triggered!"));
            for (size_t i = 0; i < (sizeof(LoadShutOfSignals) / sizeof(LoadShutOfSignal)); i++)
            {
                if (LoadShutOfSignals[i].loadswtriggered)
                {
                    Serial.print(F("   "));
                    Serial.print(Signals::Name(LoadShutOfSignals[i].id));
                    Serial.print(F(" is lower than "));
                    Serial.print(LoadShutOfSignals[i].min_sw);
                    Serial.println(Signals::Unit(LoadShutOfSignals[i].id));
                }
            }
        }
        else
        {
            Serial.println(F("LOAD SWITCHED SHUT OF has been released"));
        }
    };

    /**
     * @brief evaluates and triggers final shut of
     *
     * @return ErrorCode
     */
    LoadShutOf::ErrorCode evaluate()
    {
        LoadShutOf::ErrorCode error = LoadShutOf::Ok;
        bool loadtriggered = false;
        bool loadswtriggered = false;
        for (size_t i = 0; i < (sizeof(LoadShutOfSignals) / sizeof(LoadShutOfSignal)); i++)
        {
            if (!Signals::Active(LoadShutOfSignals[i].id))
            {
                LoadShutOfSignals[i].loadtriggered = true;
                LoadShutOfSignals[i].loadswtriggered = true;
                error = LoadShutOf::SignalNotDefined; /*
                 Serial.print(F("Error: Signal "));
                 Serial.print(Signals::Name(i.id));
                 Serial.println(F(" is not defined -> LOAD SHUT OF and LOAD SWITCHED SHUT OF will be triggered")); */
            }
            if (Signals::GetAnalogValue(LoadShutOfSignals[i].id) < LoadShutOfSignals[i].min)
                LoadShutOfSignals[i].loadtriggered = true;
            if (Signals::GetAnalogValue(LoadShutOfSignals[i].id) > LoadShutOfSignals[i].release)
                LoadShutOfSignals[i].loadtriggered = false;

            if (Signals::GetAnalogValue(LoadShutOfSignals[i].id) < LoadShutOfSignals[i].min_sw)
                LoadShutOfSignals[i].loadswtriggered = true;

            if (Signals::GetAnalogValue(LoadShutOfSignals[i].id) > LoadShutOfSignals[i].release_sw)
                LoadShutOfSignals[i].loadswtriggered = false;
            loadtriggered = (loadtriggered || LoadShutOfSignals[i].loadtriggered);
            loadswtriggered = (loadswtriggered || LoadShutOfSignals[i].loadswtriggered);
        }
        LoadShutOf::loadtriggered = loadtriggered;
        LoadShutOf::loadswtriggered = loadswtriggered;
        return error;
    }
};
static LoadShutOfHandler *LoadShutOfTask = new LoadShutOfHandler();

void LoadShutOf::setup(unsigned int interval)
{
    taskManager.scheduleFixedRate(interval, LoadShutOfTask, TIME_MILLIS, true);
}