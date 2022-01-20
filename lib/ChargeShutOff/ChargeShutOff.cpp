#include "ChargeShutOff.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "ChargeShutOffSignals.h"

struct ChargeShutOffSignal
{
    Signals::SignalId id;
    float max;
    float release;
    bool triggered;
};

bool ChargeShutOff::triggered = false;
bool ChargeShutOff::triggered_extern = false;

#define ChargeShutOffSignal(SignalID, Min, Release) {(Signals::SignalId)SignalID, Min, Release, false},
ChargeShutOffSignal ChargeShutOffSignals[] = {ChargeShutOffSignalList};
#undef ChargeShutOffSignal

class ChargeShutOffHandler : public Executable
{
public:
    void exec()
    {
        bool currentStatus = ChargeShutOff::triggered;
        evaluate();
        if (!(currentStatus == ChargeShutOff::triggered))
        {
            chargeshutoff(ChargeShutOff::triggered);
        }
        linkSignals();
    };

    /**
     * @brief does the actual shutoff
     *
     * @param triggered
     */
    void chargeshutoff(bool triggered = false)
    {
        Signals::SetDigitalValue(C_discon, triggered);
        if (triggered)
        {
            Serial.println(F("Error: CHARGE SHUT OFF has been triggered!"));
            for (size_t i = 0; i < (sizeof(ChargeShutOffSignals) / sizeof(ChargeShutOffSignal)); i++)
            {
                if (ChargeShutOffSignals[i].triggered)
                {
                    Serial.print(F("   "));
                    Serial.print(Signals::Name(ChargeShutOffSignals[i].id));
                    Serial.print(F(" is higher than "));
                    Serial.print(ChargeShutOffSignals[i].max);
                    Serial.print(Signals::Unit(ChargeShutOffSignals[i].id));
                    Serial.print(F(" ("));
                    Serial.print(Signals::GetAnalogValue(ChargeShutOffSignals[i].id));
                    Serial.print(Signals::Unit(ChargeShutOffSignals[i].id));
                    Serial.println(F(")"));
                }
            }
        }
        else
        {
            Serial.println(F("CHARGE SHUT OFF has been released"));
        }
    }

protected:
    /**
     * @brief links the various signals
     *
     */
    void linkSignals()
    {
        bool status = Signals::GetDigitalValue(C_discon);
        Signals::SetDigitalValue(C_On, !status);
        if (status)
            Signals::SetDigitalValue(Alarm, status);
        Signals::SetDigitalValue(LED1, status);
    }

    /**
     * @brief evaluates and triggers final shut off
     *
     * @return ErrorCode
     */
    ChargeShutOff::ErrorCode evaluate()
    {
        ChargeShutOff::ErrorCode error = ChargeShutOff::Ok;
        bool triggered = false;
        for (size_t i = 0; i < (sizeof(ChargeShutOffSignals) / sizeof(ChargeShutOffSignal)); i++)
        {
            if (!Signals::Active(ChargeShutOffSignals[i].id))
            {
                ChargeShutOffSignals[i].triggered = true;
                error = ChargeShutOff::SignalNotDefined;
            }
            float current_value = Signals::GetAnalogValue(ChargeShutOffSignals[i].id);
            if (current_value >= ChargeShutOffSignals[i].max)
                ChargeShutOffSignals[i].triggered = true;
            if (current_value <= ChargeShutOffSignals[i].release && ChargeShutOffSignals[i].id != MP_Charge_U)
                ChargeShutOffSignals[i].triggered = false;
            if (current_value > Signals::GetAnalogValue(MP_Batt_U) && ChargeShutOffSignals[i].id == MP_Charge_U)
                ChargeShutOffSignals[i].triggered = false;
            triggered = (triggered || ChargeShutOffSignals[i].triggered);
        }
        ChargeShutOff::triggered = (triggered || ChargeShutOff::triggered_extern);
        return error;
    }
};
static ChargeShutOffHandler *ChargeShutOffTask = new ChargeShutOffHandler();

/**
 * @brief sets up the charge shut off
 *
 * @param interval the interval the libary will check if the status has changed and take action in ms
 */
void ChargeShutOff::setup(unsigned int interval)
{
    ChargeShutOffTask->chargeshutoff(true);
    taskManager.scheduleFixedRate(interval, ChargeShutOffTask, TIME_MILLIS, true);
}
void ChargeShutOff::trigger()
{
    triggered_extern = true;
    ChargeShutOffTask->chargeshutoff(triggered_extern);
};
void ChargeShutOff::release()
{
    triggered_extern = false;
    ChargeShutOffTask->chargeshutoff(triggered_extern);
};