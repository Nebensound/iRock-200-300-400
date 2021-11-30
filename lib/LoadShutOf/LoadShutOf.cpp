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
const LoadShutOfSignal LoadShutOfSignals[] = {LoadShutOfSignalList};
#undef LoadShutOfSignal

class LoadShutOfHandler : public Executable
{
    void exec()
    {
        if (Signals::GetDigitalValue(Main_Relay))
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
        }
    };

    void loadshutof(bool triggered)
    {
        Signals::SetDigitalValue(L_discon, triggered);
        Signals::SetDigitalValue(L_On, !triggered);
        Signals::SetDigitalValue(Alarm, triggered);
    };

    void loadswshutof(bool triggered)
    {
        Signals::SetDigitalValue(L_sw_discon, triggered);
        Signals::SetDigitalValue(L_sw_On, !triggered);
        Signals::SetDigitalValue(Alarm, triggered);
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
        for (LoadShutOfSignal i : LoadShutOfSignals)
        {
            if (!Signals::Active(i.id))
            {
                i.loadtriggered = true;
                i.loadswtriggered = true;
                error = LoadShutOf::SignalNotDefined;
                Serial.print(F("Error: Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.println(F(" is not defined -> LOAD SHUT OF and LOAD SWITCHED SHUT OF will be triggered"));
            }
            if (Signals::GetAnalogValue(i.id) < i.min)
            {
                i.loadtriggered = true;
                Serial.print(F("Error: Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.print(F(" is lower than "));
                Serial.print(i.min);
                Serial.print(Signals::Unit(i.id));
                Serial.println(F(" -> LOAD SHUT OF will be triggered"));
            }
            if (Signals::GetAnalogValue(i.id) > i.release)
            {
                i.loadtriggered = false;
                Serial.print(F("Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.print(F(" is hieger than "));
                Serial.print(i.release);
                Serial.print(Signals::Unit(i.id));
                Serial.println(F(" -> LOAD SHUT OF will be released"));
            }
            if (Signals::GetAnalogValue(i.id) < i.min_sw)
            {
                i.loadtriggered = true;
                Serial.print(F("Error: Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.print(F(" is lower than "));
                Serial.print(i.min_sw);
                Serial.print(Signals::Unit(i.id));
                Serial.println(F(" -> LOAD SWITCHED SHUT OF will be triggered"));
            }
            if (Signals::GetAnalogValue(i.id) > i.release_sw)
            {
                i.loadtriggered = false;
                Serial.print(F("Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.print(F(" is hieger than "));
                Serial.print(i.release_sw);
                Serial.print(Signals::Unit(i.id));
                Serial.println(F(" -> LOAD SWITCHED SHUT OF will be released"));
            }
            loadtriggered = (loadtriggered || i.loadtriggered);
            loadswtriggered = (loadswtriggered || i.loadswtriggered);
        }
        LoadShutOf::loadtriggered = loadtriggered;
        LoadShutOf::loadswtriggered = loadswtriggered;
        return error;
    }
};
static LoadShutOfHandler *LoadShutOfTask = new LoadShutOfHandler();

void LoadShutOf::setup(unsigned int intervall)
{
    taskManager.scheduleFixedRate(intervall, LoadShutOfTask, TIME_MILLIS, true);
}