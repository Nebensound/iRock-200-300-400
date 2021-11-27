#include "FinalShutOf.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#define FinalShutOfSignal(SignalId, Min, Max) \
    SignalId,

#include "FinalShutOfSignals.h"

typedef enum
{
    FinalShutOfSignalList NoSignal
} FinalShutOfSignalTable;
#undef FinalShutOfSignal

struct FinalShutOfSignal
{
    Signals::SignalId id;
    SQ15x16 min;
    SQ15x16 max;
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
    ErrorCode evaluate()
    {
        ErrorCode error = Ok;
        bool finalshutof = false;
        for (Signals::SignalId i = Signals::FirstSignal; i < Signals::LastSignal; i = Signals::NextSignal(i))
        {
            if (!Signals::Active(FinalShutOfSignals[i].id))
            {
                finalshutof = true;
                error = SignalNotDefined;
            }
            if (Signals::GetAnalogValue(FinalShutOfSignals[i].id) < FinalShutOfSignals[i].min || Signals::GetAnalogValue(FinalShutOfSignals[i].id) > FinalShutOfSignals[i].max)
            {
                finalshutof = true;
            }
            if (finalshutof)
            {
                Signals::SetDigitalValue(Main_Relay, false);
                Signals::SetDigitalValue(GPO_Load, false);
                Signals::SetDigitalValue(GPO_Load_sw, false);
                Signals::SetDigitalValue(GPO_Charge, false);
                Serial.println(F("FINAL SHUT OF"));
                Serial.print(Signals::Name(i));
                Serial.print(F(" triggered"));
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