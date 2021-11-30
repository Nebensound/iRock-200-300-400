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
        if (Signals::GetDigitalValue(Main_Relay))
            evaluate();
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
                Signals::SetDigitalValue(Alarm, true);

                Serial.print(F("Error: Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.println(F(" triggered FINAL SHUT OF"));
            }
        }
        return error;
    }
};
static FinalShutOfHandler *FinalShutOfTask = new FinalShutOfHandler();

void FinalShutOf::setup(unsigned int intervall)
{
    taskManager.scheduleFixedRate(intervall, FinalShutOfTask, TIME_MILLIS, true);
}