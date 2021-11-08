#include "FinalShutOf.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "FinalShutOfSignals.h"

struct FinalShutOfSignal
{
    Signals::SignalId id;
    float min;
    float max;
};

#define FinalShutOfSignal(SignalID, Min, Max) {(Signals::SignalId)SignalID, Min, Max},
const FinalShutOfSignal FinalShutOfSignals[] = {FinalShutOfSignalList};
#undef FinalShutOfSignal

class FinalShutOfHandler : public Executable
{
    void exec()
    {
        Serial.println("TEST");
    };

    /**
     * @brief evaluates and triggers final shut of
     *
     * @return ErrorCode
     */
    FinalShutOf::ErrorCode evaluate()
    {
        FinalShutOf::ErrorCode error = FinalShutOf::Ok;
        bool finalshutof = false;
        for (FinalShutOfSignal i : FinalShutOfSignals)
        {
            if (!Signals::Active(i.id))
            {
                finalshutof = true;
                error = FinalShutOf::SignalNotDefined;
            }
            if (Signals::GetAnalogValue(i.id) < i.min || Signals::GetAnalogValue(i.id) > i.max || finalshutof)
            {
                Signals::SetDigitalValue(Main_Relay, false);
                Signals::SetDigitalValue(GPO_Load, false);
                Signals::SetDigitalValue(GPO_Load_sw, false);
                Signals::SetDigitalValue(GPO_Charge, false);
            }
        }
        return error;
    }
};
static FinalShutOfHandler *FSOH = new FinalShutOfHandler();

void FinalShutOf::setup(unsigned int intervall)
{
    taskManager.scheduleFixedRate(intervall, FSOH, TIME_MILLIS, true);
}