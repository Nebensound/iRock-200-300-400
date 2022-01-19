#include "FinalShutOf.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "FinalShutOfSignals.h"

struct FinalShutOfSignal
{
    Signals::SignalId id;
    float min;
    float max;
    bool triggered;
};

bool FinalShutOf::triggered = false;

#define FinalShutOfSignal(SignalID, Min, Max) {(Signals::SignalId)SignalID, Min, Max, false},
FinalShutOfSignal FinalShutOfSignals[] = {FinalShutOfSignalList};
#undef FinalShutOfSignal

class FinalShutOfHandler : public Executable
{
    void exec()
    {
        bool currentStatus = FinalShutOf::triggered;
        evaluate();
        if (!(currentStatus == FinalShutOf::triggered))
        {
            finalshutof(FinalShutOf::triggered);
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
            Serial.println(F("Error: FINAL SHUT OF has been triggered!"));
            for (size_t i = 0; i < (sizeof(FinalShutOfSignals) / sizeof(FinalShutOfSignal)); i++)
            {
                if (FinalShutOfSignals[i].triggered)
                {
                    Serial.print(F("   "));
                    Serial.print(Signals::Name(FinalShutOfSignals[i].id));
                    Serial.print(F(" is lower than "));
                    Serial.print(FinalShutOfSignals[i].min);
                    Serial.print(Signals::Unit(FinalShutOfSignals[i].id));
                    Serial.print(F(" or higher than "));
                    Serial.print(FinalShutOfSignals[i].max);
                    Serial.println(Signals::Unit(FinalShutOfSignals[i].id));
                }
            }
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
        for (size_t i = 0; i < (sizeof(FinalShutOfSignals) / sizeof(FinalShutOfSignal)); i++)
        {
            /* Serial.print(Signals::Name(FinalShutOfSignals[i].id));
            Serial.print(": ");
            Serial.print(Signals::GetAnalogValue(FinalShutOfSignals[i].id));
            Serial.print("//");
            Serial.println(Signals::GetAnalogRaw(FinalShutOfSignals[i].id)); */
            if (!Signals::Active(FinalShutOfSignals[i].id))
            {
                FinalShutOfSignals[i].triggered = true;
                error = FinalShutOf::SignalNotDefined; /*
                 Serial.print(F("Error: Signal "));
                 Serial.print(Signals::Name(i.id));
                 Serial.println(F(" is not defined -> FINAL SHUT OF will be triggered")); */
            }
            float current_value = Signals::GetAnalogValue(FinalShutOfSignals[i].id);
            if (current_value <= FinalShutOfSignals[i].min)
                FinalShutOfSignals[i].triggered = true;

            if (current_value >= FinalShutOfSignals[i].max)
                FinalShutOfSignals[i].triggered = true;

            triggered = (triggered || FinalShutOfSignals[i].triggered);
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