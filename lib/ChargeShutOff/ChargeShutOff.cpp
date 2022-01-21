#include "ChargeShutOff.h"
#include <TaskManagerIO.h>
#include <Signals.h>
#include <Compare.h>
#include <Cli.h>

#include "ChargeShutOffSignals.h"

struct ChargeShutOffSignal
{
    Signals::SignalId id;
    Compare::Limit<float> limit;
    bool triggered;
};

bool ChargeShutOff::triggered = false;
bool ChargeShutOff::triggered_extern = false;

#define ChargeShutOffSignal(SignalID, Mode, Min, Min_Release, Max, Max_Release) {(Signals::SignalId)SignalID, {(Compare::LimitMode)Compare::Mode, (float)Min, (float)Min_Release, (float)Max, (float)Max_Release}, false},
ChargeShutOffSignal ChargeShutOffSignals[] = {ChargeShutOffSignalList};
#undef ChargeShutOffSignal

class ChargeShutOffHandler : public Executable
{
public:
    void exec()
    {
        bool currentStatus = ChargeShutOff::triggered;
        ChargeShutOff::ErrorCode error;
        error = evaluate();
        if (error == ChargeShutOff::SignalNotDefined)
        {
            String error;
            error = "CHARGE SHUT OFF is configured incorrect";
            Cli::printError(error);
        }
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
            String error;
            error = "CHARGE SHUT OFF has been triggered!";
            size_t i_size = sizeof(ChargeShutOffSignals) / sizeof(ChargeShutOffSignal);
            for (size_t i = 0; i < i_size; i++)
            {
                ChargeShutOffSignal thisSignal;
                thisSignal = ChargeShutOffSignals[i];
                String thisError;
                thisError = Compare::print(Signals::GetAnalogValue(thisSignal.id), thisSignal.limit, Signals::Name(thisSignal.id), Signals::Unit(thisSignal.id), true, 3);
                if (thisError != "")
                    error = error + "\n" + thisError;
            }
            Cli::printError(error);
            return;
        }
        else
        {
            String error;
            error = "CHARGE SHUT OFF has been released";
            Cli::printInfo(error);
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
        size_t i_size = sizeof(ChargeShutOffSignals) / sizeof(ChargeShutOffSignal);
        for (size_t i = 0; i < i_size; i++)
        {
            ChargeShutOffSignal thisSignal;
            thisSignal = ChargeShutOffSignals[i];
            if (!Signals::Active(thisSignal.id))
            {
                thisSignal.triggered = true;
                error = ChargeShutOff::SignalNotDefined;
            }
            Compare::compare_result compare_result = Compare::calc<float>(Signals::GetAnalogValue(thisSignal.id), thisSignal.limit);
            switch (thisSignal.limit.mode)
            {
            case Compare::NoCompare:
                thisSignal.triggered = false;
                break;
            case Compare::MaxCompare:
                if (compare_result.max.trigger)
                    thisSignal.triggered = true;
                if (compare_result.max.release)
                    thisSignal.triggered = false;
                break;
            case Compare::MinCompare:
                if (compare_result.min.trigger)
                    thisSignal.triggered = true;
                if (compare_result.min.release)
                    thisSignal.triggered = false;
                break;
            case Compare::AllCompare:
                if (compare_result.min.trigger || compare_result.max.trigger)
                    thisSignal.triggered = true;
                if (compare_result.min.release && compare_result.max.release)
                    thisSignal.triggered = false;
                break;

            default:
                thisSignal.triggered = true;
                break;
            }

            triggered = (triggered || thisSignal.triggered);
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
    ChargeShutOffTask->chargeshutoff(false);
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