#include "ChargeShutOf.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "ChargeShutOfSignals.h"

struct ChargeShutOfSignal
{
    Signals::SignalId id;
    float max;
    float release;
    bool triggered;
};

bool ChargeShutOf::triggered = false;

#define ChargeShutOfSignal(SignalID, Min, Release) {(Signals::SignalId)SignalID, Min, Release, false},
ChargeShutOfSignal ChargeShutOfSignals[] = {ChargeShutOfSignalList};
#undef ChargeShutOfSignal

class ChargeShutOfHandler : public Executable
{
    void exec()
    {
        bool currentStatus = ChargeShutOf::triggered;
        evaluate();
        if (!(currentStatus == ChargeShutOf::triggered))
        {
            chargeshutof(ChargeShutOf::triggered);
        }
        linkSignals();
    };

    void linkSignals()
    {
        bool status = Signals::GetDigitalValue(C_discon);
        Signals::SetDigitalValue(C_On, !status);
        if (status)
            Signals::SetDigitalValue(Alarm, status);
        Signals::SetDigitalValue(LED1, status);
    }

    void chargeshutof(bool triggered)
    {
        Signals::SetDigitalValue(C_discon, triggered);
        if (triggered)
        {
            Serial.println(F("Error: CHARGE SHUT OF has been triggered!"));
            for (size_t i = 0; i < (sizeof(ChargeShutOfSignals) / sizeof(ChargeShutOfSignal)); i++)
            {
                if (ChargeShutOfSignals[i].triggered)
                {
                    Serial.print(F("   "));
                    Serial.print(Signals::Name(ChargeShutOfSignals[i].id));
                    Serial.print(F(" is higher than "));
                    Serial.print(ChargeShutOfSignals[i].max);
                    Serial.println(Signals::Unit(ChargeShutOfSignals[i].id));
                }
            }
        }
        else
        {
            Serial.println(F("CHARGE SHUT OF has been released"));
        }
    }

    /**
     * @brief evaluates and triggers final shut of
     *
     * @return ErrorCode
     */
    ChargeShutOf::ErrorCode evaluate()
    {
        ChargeShutOf::ErrorCode error = ChargeShutOf::Ok;
        bool triggered = false;
        for (size_t i = 0; i < (sizeof(ChargeShutOfSignals) / sizeof(ChargeShutOfSignal)); i++)
        {
            if (!Signals::Active(ChargeShutOfSignals[i].id))
            {
                ChargeShutOfSignals[i].triggered = true;
                error = ChargeShutOf::SignalNotDefined; /*
                 Serial.print(F("Error: Signal "));
                 Serial.print(Signals::Name(i.id));
                 Serial.println(F(" is not defined -> LOAD SHUT OF and LOAD SWITCHED SHUT OF will be triggered")); */
            }
            if (Signals::GetAnalogValue(ChargeShutOfSignals[i].id) >= ChargeShutOfSignals[i].max)
                ChargeShutOfSignals[i].triggered = true;
            if (Signals::GetAnalogValue(ChargeShutOfSignals[i].id) <= ChargeShutOfSignals[i].release && ChargeShutOfSignals[i].id != MP_Charge_U)
                ChargeShutOfSignals[i].triggered = false;
            if (Signals::GetAnalogValue(ChargeShutOfSignals[i].id) > Signals::GetAnalogValue(MP_Batt_U) && ChargeShutOfSignals[i].id == MP_Charge_U)
                ChargeShutOfSignals[i].triggered = false;
            triggered = (triggered || ChargeShutOfSignals[i].triggered);
        }
        ChargeShutOf::triggered = triggered;
        return error;
    }
};
static ChargeShutOfHandler *ChargeShutOfTask = new ChargeShutOfHandler();

void ChargeShutOf::setup(unsigned int interval)
{
    taskManager.scheduleFixedRate(interval, ChargeShutOfTask, TIME_MILLIS, true);
}