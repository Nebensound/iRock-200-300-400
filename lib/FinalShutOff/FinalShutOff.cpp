#include "FinalShutOff.h"
#include <TaskManagerIO.h>
#include <Signals.h>
#include <Compare.h>
#include <Cli.h>

#include "FinalShutOffSignals.h"

struct FinalShutOffSignal
{
    Signals::SignalId id;
    Compare::Limit<float> limit;
    bool triggered;
};

bool FinalShutOff::triggered = false;
bool FinalShutOff::triggered_extern = false;

#define FinalShutOffSignal(SignalID, Mode, Min, Min_Release, Max, Max_Release) {(Signals::SignalId)SignalID, {(Compare::LimitMode)Compare::Mode, (float)Min, (float)Min_Release, (float)Max, (float)Max_Release}, false},
FinalShutOffSignal FinalShutOffSignals[] = {FinalShutOffSignalList};
#undef FinalShutOffSignal
class FinalShutOffHandler : public Executable
{
public:
    void exec()
    {
        bool currentStatus = FinalShutOff::triggered;
        FinalShutOff::ErrorCode error;
        error = evaluate();
        if (error == FinalShutOff::SignalNotDefined)
        {
            String error;
            error = "FINAL SHUT OFF is configured incorrect";
            Cli::printError(error);
        }
        if (!(currentStatus == FinalShutOff::triggered) && !FinalShutOff::triggered)
        {
            finalshutof(FinalShutOff::triggered);
        }
    };

    void finalshutof(bool triggered)
    {
        Signals::SetDigitalValue(Main_Relay, !triggered);
        Signals::SetDigitalValue(L_discon, triggered);
        Signals::SetDigitalValue(L_sw_discon, triggered);
        Signals::SetDigitalValue(C_discon, triggered);
        Signals::SetDigitalValue(Alarm, triggered);
        if (triggered)
        {
            Signals::SetDigitalValue(BU_C1, false);
            Signals::SetDigitalValue(BU_C2, false);
            Signals::SetDigitalValue(BU_C3, false);
            Signals::SetDigitalValue(BU_C4, false);
        }
        if (triggered)
        {
            String error;
            error = "FINAL SHUT OFF has been triggered!";
            size_t i_size = sizeof(FinalShutOffSignals) / sizeof(FinalShutOffSignal);
            for (size_t i = 0; i < i_size; i++)
            {
                FinalShutOffSignal thisSignal;
                thisSignal = FinalShutOffSignals[i];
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
            error = "FINAL SHUT OFF has been armed";
            Cli::printInfo(error);
        }
    };

protected:
    /**
     * @brief evaluates and triggers final shut off
     *
     * @return ErrorCode
     */
    FinalShutOff::ErrorCode evaluate()
    {
        FinalShutOff::ErrorCode error = FinalShutOff::Ok;
        bool triggered = false;
        for (size_t i = 0; i < (sizeof(FinalShutOffSignals) / sizeof(FinalShutOffSignal)); i++)
        {
            FinalShutOffSignal thisSignal;
            Compare::compare_result compare_result;
            if (!Signals::Active(thisSignal.id))
            {
                thisSignal.triggered = true;
                error = FinalShutOff::SignalNotDefined;
                Compare::compare_result compare_result = Compare::calc<float>(Signals::GetAnalogValue(thisSignal.id), thisSignal.limit);
                switch (thisSignal.limit.mode)
                {
                case Compare::NoCompare:
                    thisSignal.triggered = false;
                    break;
                case Compare::MaxCompare:
                    if (compare_result.max.trigger)
                        thisSignal.triggered = true;
                    break;
                case Compare::MinCompare:
                    if (compare_result.min.trigger)
                        thisSignal.triggered = true;
                    break;
                case Compare::AllCompare:
                    if (compare_result.min.trigger || compare_result.max.trigger)
                        thisSignal.triggered = true;
                    break;

                default:
                    thisSignal.triggered = true;
                    break;
                }

                triggered = (triggered || thisSignal.triggered);
            }
        }
        FinalShutOff::triggered = triggered;
        return error;
    }
};
static FinalShutOffHandler *FinalShutOffTask = new FinalShutOffHandler();

void FinalShutOff::setup(unsigned int interval)
{
    FinalShutOffTask->finalshutof(false);
    taskManager.scheduleFixedRate(interval, FinalShutOffTask, TIME_MILLIS, true);
}
void FinalShutOff::trigger()
{
    triggered_extern = true;
    FinalShutOffTask->finalshutof(true);
}