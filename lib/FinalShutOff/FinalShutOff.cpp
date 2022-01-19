#include "FinalShutOff.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "FinalShutOffSignals.h"

struct FinalShutOffSignal
{
    Signals::SignalId id;
    float min;
    float max;
    bool triggered;
};

bool FinalShutOff::triggered = false;

#define FinalShutOffSignal(SignalID, Min, Max) {(Signals::SignalId)SignalID, Min, Max, false},
FinalShutOffSignal FinalShutOffSignals[] = {FinalShutOffSignalList};
#undef FinalShutOffSignal

class FinalShutOffHandler : public Executable
{
    void exec()
    {
        bool currentStatus = FinalShutOff::triggered;
        evaluate();
        if (!(currentStatus == FinalShutOff::triggered))
        {
            finalshutof(FinalShutOff::triggered);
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
            Serial.println(F("Error: FINAL SHUT OFF has been triggered!"));
            for (size_t i = 0; i < (sizeof(FinalShutOffSignals) / sizeof(FinalShutOffSignal)); i++)
            {
                if (FinalShutOffSignals[i].triggered)
                {
                    Serial.print(F("   "));
                    Serial.print(Signals::Name(FinalShutOffSignals[i].id));
                    Serial.print(F(" is lower than "));
                    Serial.print(FinalShutOffSignals[i].min);
                    Serial.print(Signals::Unit(FinalShutOffSignals[i].id));
                    Serial.print(F(" or higher than "));
                    Serial.print(FinalShutOffSignals[i].max);
                    Serial.println(Signals::Unit(FinalShutOffSignals[i].id));
                }
            }
        }
    };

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
            /* Serial.print(Signals::Name(FinalShutOffSignals[i].id));
            Serial.print(": ");
            Serial.print(Signals::GetAnalogValue(FinalShutOffSignals[i].id));
            Serial.print("//");
            Serial.println(Signals::GetAnalogRaw(FinalShutOffSignals[i].id)); */
            if (!Signals::Active(FinalShutOffSignals[i].id))
            {
                FinalShutOffSignals[i].triggered = true;
                error = FinalShutOff::SignalNotDefined; /*
                 Serial.print(F("Error: Signal "));
                 Serial.print(Signals::Name(i.id));
                 Serial.println(F(" is not defined -> FINAL SHUT OFF will be triggered")); */
            }
            float current_value = Signals::GetAnalogValue(FinalShutOffSignals[i].id);
            if (current_value <= FinalShutOffSignals[i].min)
                FinalShutOffSignals[i].triggered = true;

            if (current_value >= FinalShutOffSignals[i].max)
                FinalShutOffSignals[i].triggered = true;

            triggered = (triggered || FinalShutOffSignals[i].triggered);
        }
        FinalShutOff::triggered = triggered;
        return error;
    }
};
static FinalShutOffHandler *FinalShutOffTask = new FinalShutOffHandler();

void FinalShutOff::setup(unsigned int interval)
{
    taskManager.scheduleFixedRate(interval, FinalShutOffTask, TIME_MILLIS, true);
}