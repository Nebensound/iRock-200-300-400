#include "FinalShutOf.h"
#include <TaskManagerIO.h>
#include <Utility.h>
#include <Signals.h>

#include "FinalShutOfSignals.h"

struct FinalShutOfSignal
{
    Signals::SignalId id;
    SQ15x16 max;
    SQ15x16 min;
    bool triggered;
};

bool FinalShutOf::triggered = false;

#define FinalShutOfSignal(SignalID, Min, Max) {(Signals::SignalId)SignalID, Min, Max, false},
const FinalShutOfSignal FinalShutOfSignals[] = {FinalShutOfSignalList};
#undef FinalShutOfSignal

class FinalShutOfHandler : public Executable
{
    void exec()
    {
        if (Signals::GetDigitalValue(Main_Relay))
        {
            bool currentStatus = FinalShutOf::triggered;
            evaluate();
            if (!(currentStatus == FinalShutOf::triggered))
            {
                finalshutof(FinalShutOf::triggered);
            }
        }
    };

    void finalshutof(bool triggered)
    {
        if (triggered)
        {
            Signals::SetDigitalValue(Main_Relay, false);
            Signals::SetDigitalValue(L_discon, true);
            Signals::SetDigitalValue(L_sw_discon, true);
            Signals::SetDigitalValue(C_discon, true);
            Signals::SetDigitalValue(Alarm, true);
        }
    };

    /**
     * @brief evaluates and triggers final shut of
     *
     * @return ErrorCode
     */
    FinalShutOf::ErrorCode evaluate()
    {
        FinalShutOf::ErrorCode error = FinalShutOf::Ok;
        bool triggered = false;
        for (FinalShutOfSignal i : FinalShutOfSignals)
        {
            if (!Signals::Active(i.id))
            {
                i.triggered = true;
                error = FinalShutOf::SignalNotDefined;
                Serial.print(F("Error: Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.println(F(" is not defined -> FINAL SHUT OF will be triggered"));
            }
            if (Signals::GetAnalogValue(i.id) < i.min)
            {
                i.triggered = true;
                Serial.print(F("Error: Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.print(F(" is lower than "));
                Serial.print(Utility::FormatSQ15x16(i.min,2));
                Serial.print(Signals::Unit(i.id));
                Serial.println(F(" -> FINAL SHUT OF will be triggered"));
            }
            if (Signals::GetAnalogValue(i.id) > i.max)
            {
                i.triggered = true;
                Serial.print(F("Error: Signal "));
                Serial.print(Signals::Name(i.id));
                Serial.print(F(" is lower than "));
                Serial.print(Utility::FormatSQ15x16(i.max, 2));
                Serial.print(Signals::Unit(i.id));
                Serial.println(F(" -> FINAL SHUT OF will be triggered"));
            }
            triggered = (triggered || i.triggered);
        }
        FinalShutOf::triggered = triggered;
        return error;
    }
};
static FinalShutOfHandler *FinalShutOfTask = new FinalShutOfHandler();

void FinalShutOf::setup(unsigned int interval)
{
    taskManager.scheduleFixedRate(interval, FinalShutOfTask, TIME_MILLIS, true);
}
