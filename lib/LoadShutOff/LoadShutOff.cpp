#include "LoadShutOff.h"
#include <TaskManagerIO.h>
#include <Signals.h>
#include <Compare.h>
#include <Cli.h>

#include "LoadShutOffSignals.h"

struct LoadShutOffSignal
{
    Signals::SignalId id;
    Compare::Limit<float> limit;
    bool triggered;
};

bool LoadShutOff::loadtriggered = false;
bool LoadShutOff::loadswtriggered = false;
bool LoadShutOff::loadtriggered_extern = false;
bool LoadShutOff::loadswtriggered_extern = false;

#define LoadShutOffSignal(SignalID, Mode, Min, Min_Release, Max, Max_Release) {(Signals::SignalId)SignalID, {(Compare::LimitMode)Compare::Mode, (float)Min, (float)Min_Release, (float)Max, (float)Max_Release}, false},
LoadShutOffSignal LoadShutOffSignals[] = {LoadShutOffSignalList};
#undef LoadShutOffSignal
#define LoadShutOffSwSignal(SignalID, Mode, Min, Min_Release, Max, Max_Release) {(Signals::SignalId)SignalID, {(Compare::LimitMode)Compare::Mode, (float)Min, (float)Min_Release, (float)Max, (float)Max_Release}, false},
LoadShutOffSignal LoadShutOffSwSignals[] = {LoadShutOffSwSignalList};
#undef LoadShutOffSwSignal

class LoadShutOffHandler : public Executable
{
public:
    void exec()
    {
        bool currentLoadStatus = LoadShutOff::loadtriggered;
        bool currentLoadswStatus = LoadShutOff::loadswtriggered;
        LoadShutOff::ErrorCode error;
        for (size_t i = 0; i < 2; i++)
        {
            error = evaluate((bool)i);
            if (error == LoadShutOff::SignalNotDefined)
            {
                String error;
                error = (i) ? "LOAD SHUT OFF is configured incorrect" : "LOAD SWITCHED SHUT OFF is configured incorrect";
                Cli::printError(error);
            }
        }
        if (!(currentLoadStatus == LoadShutOff::loadtriggered))
            loadshutoff(LoadShutOff::loadtriggered);
        if (!(currentLoadswStatus == LoadShutOff::loadswtriggered))
            loadshutoff(LoadShutOff::loadswtriggered, true);
        linkSignals();
    };
    void loadshutoff(bool triggered, bool switched = false, LoadShutOff::ErrorCode error = LoadShutOff::Ok)
    {
        if (!switched)
            Signals::SetDigitalValue(L_discon, triggered);
        else
            Signals::SetDigitalValue(L_sw_discon, triggered);
        if (triggered)
        {
            String error;
            error = (!switched) ? "LOAD SHUT OFF has been triggered!" : "LOAD SWITCHED SHUT OFF has been triggered!";
            size_t i_size = (!switched) ? sizeof(LoadShutOffSignals) / sizeof(LoadShutOffSignal) : sizeof(LoadShutOffSwSignals) / sizeof(LoadShutOffSignal);
            for (size_t i = 0; i < i_size; i++)
            {
                LoadShutOffSignal thisSignal;
                thisSignal = (!switched) ? LoadShutOffSignals[i] : LoadShutOffSwSignals[i];
                String thisError;
                thisError = Compare::print(Signals::GetAnalogValue(thisSignal.id), thisSignal.limit, Signals::Name(thisSignal.id), Signals::Unit(thisSignal.id), true, 3);
                if (thisError != "")
                    error = error + "\n" + thisError;
            }
            Cli::printError(error);
            return;
        }
        else
        {
            String error;
            error = (!switched) ? "LOAD SHUT OFF has been released" : "LOAD SWITCHED SHUT OFF has been released";
            Cli::printInfo(error);
        }
    }
    inline void loadswshutof(bool triggered) { loadshutoff(triggered, true); };

protected:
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

    /**
     * @brief evaluates and triggers final shut off
     *
     * @return ErrorCode
     */
    LoadShutOff::ErrorCode evaluate(bool switched = false)
    {
        LoadShutOff::ErrorCode error = LoadShutOff::Ok;
        bool thisTriggered = false;
        size_t i_size = (!switched) ? sizeof(LoadShutOffSignals) / sizeof(LoadShutOffSignal) : sizeof(LoadShutOffSwSignals) / sizeof(LoadShutOffSignal);
        for (size_t i = 0; i < i_size; i++)
        {
            LoadShutOffSignal thisSignal;
            thisSignal = (!switched) ? LoadShutOffSignals[i] : LoadShutOffSwSignals[i];
            if (!Signals::Active(thisSignal.id))
            {
                thisSignal.triggered = true;
                error = LoadShutOff::SignalNotDefined;
            }
            Compare::compare_result compare_result = Compare::calc<float>(Signals::GetAnalogValue(thisSignal.id), thisSignal.limit);
            switch (thisSignal.limit.mode)
            {
            case Compare::NoCompare:
                thisSignal.triggered = false;
                break;
            case Compare::MaxCompare:
                if (compare_result.max.trigger)
                    thisSignal.triggered = true;
                if (compare_result.max.release)
                    thisSignal.triggered = false;
                break;
            case Compare::MinCompare:
                if (compare_result.min.trigger)
                    thisSignal.triggered = true;
                if (compare_result.min.release)
                    thisSignal.triggered = false;
                break;
            case Compare::AllCompare:
                if (compare_result.min.trigger || compare_result.max.trigger)
                    thisSignal.triggered = true;
                if (compare_result.min.release && compare_result.max.release)
                    thisSignal.triggered = false;
                break;

            default:
                thisSignal.triggered = true;
                break;
            }

            thisTriggered = (thisTriggered || thisSignal.triggered);
        }
        if (!switched)
            LoadShutOff::loadtriggered = (thisTriggered || LoadShutOff::loadtriggered_extern);
        else
            LoadShutOff::loadswtriggered = (thisTriggered || LoadShutOff::loadswtriggered_extern);
        return error;
    }
};
static LoadShutOffHandler *LoadShutOffTask = new LoadShutOffHandler();

void LoadShutOff::setup(unsigned int interval)
{
    LoadShutOffTask->loadshutoff(false, false);
    LoadShutOffTask->loadshutoff(false, true);
    taskManager.scheduleFixedRate(interval, LoadShutOffTask, TIME_MILLIS, true);
}

void LoadShutOff::trigger()
{
    loadtriggered_extern = true;
    LoadShutOffTask->loadshutoff(true);
};
void LoadShutOff::release()
{
    loadtriggered_extern = false;
    LoadShutOffTask->loadshutoff(false);
};
void LoadShutOff::trigger_sw()
{
    loadswtriggered_extern = true;
    LoadShutOffTask->loadswshutof(true);
};
void LoadShutOff::release_sw()
{
    loadswtriggered_extern = false;
    LoadShutOffTask->loadswshutof(false);
};