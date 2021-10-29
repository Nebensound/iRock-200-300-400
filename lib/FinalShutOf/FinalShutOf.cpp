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
    void exec(){

    };
};
static FinalShutOfHandler *FinalShutOfTask;

void FinalShutOf::setup(unsigned int intervall)
{
}