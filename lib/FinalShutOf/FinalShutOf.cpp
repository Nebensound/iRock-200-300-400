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
        for (size_t i = 0; i < NoSignal; i++)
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
                Signals::SetDigitalValue(MR_On, false);
                Signals::SetDigitalValue(MR_Off, true);
                Signals::SetDigitalValue(Main_On, false);
            }
        }
        return error;
    }
};
static FinalShutOfHandler *FinalShutOfTask;

void FinalShutOf::setup(unsigned int intervall)
{
    taskManager.scheduleFixedRate(intervall, FinalShutOfTask, TIME_MILLIS, true);
}