#include "Charging.h"
#include <TaskManagerIO.h>
#include <Signals.h>
#include <AceSorting.h>
#include <Compare.h>
#include <FinalShutOff.h>

#include "ChargingSignals.h"

using ace_sorting::shellSortKnuth;

struct ChargingSignal
{
    Signals::SignalId id;
    Signals::SignalId bu;
    Compare::Limit<float> limit;
    bool active;
    float error;
};

unsigned int Charging::parallelBalance = 1;
bool Charging::active = false;
unsigned int Charging::recovertime = 0;

#define ChargingSignal(SignalID, BU, Mode, Min, Min_Release, Max, Max_Release) {(Signals::SignalId)SignalID, (Signals::SignalId)BU, {(Compare::LimitMode)Compare::Mode, (float)Min, (float)Min_Release, (float)Max, (float)Max_Release}, false},
ChargingSignal ChargingSignals[] = {ChargingSignalList};
#undef ChargingSignal

class ChargingHandler : public Executable
{
    void exec()
    {
        balance(false);
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            Signals::ResetSignal(ChargingSignals[i].id, false, true, false, false);
        }
        taskManager.yieldForMicros(Charging::recovertime * 1000);
        bool lastActive = Charging::active;
        Charging::active = Signals::GetAnalogValue(AD_Shunt) > 1.0 || (Signals::GetAnalogValue(MP_C1) + Signals::GetAnalogValue(MP_C2) + Signals::GetAnalogValue(MP_C3) + Signals::GetAnalogValue(MP_C4)) > 13.5;
        if (Charging::active)
        {
            evaluate();
            balance();
        }
        if (!Charging::active && lastActive != Charging::active)
        {
            balance(false);
        }
    }

    /**
     * @brief triggers the set balancers
     *
     */
    void balance(bool automatic = true)
    {
        if (!automatic)
        {
            for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
            {
                ChargingSignals[i].active = false;
            }
        }
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            Signals::SetDigitalValue(ChargingSignals[i].bu, ChargingSignals[i].active);
        }
    }

    /**
     * @brief evaluates and triggers final shut off
     *
     * @return ErrorCode
     */
    Charging::ErrorCode evaluate()
    {
        Charging::ErrorCode error = Charging::Ok;
        float batvoltage = 0.0;
        // calc bat voltage
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            ChargingSignals[i].error = Signals::GetAnalogValue(ChargingSignals[i].id); // temporary set error to cell voltage for further calculations
            batvoltage = batvoltage + ChargingSignals[i].error;
        }
        // calc and set error
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            ChargingSignals[i].error = ChargingSignals[i].error - (batvoltage / (sizeof(ChargingSignals) / sizeof(ChargingSignal)));
            ChargingSignals[i].active = false; // reset all actives
        }
        shellSortKnuth(ChargingSignals, (sizeof(ChargingSignals) / sizeof(ChargingSignal)), [](ChargingSignal a, ChargingSignal b)
                       { return a.error > b.error; });
        for (size_t i = 0; i < Charging::parallelBalance; i++)
        {
            Compare::compare_result compare_result = Compare::calc(ChargingSignals[i].error, ChargingSignals[i].limit);

            ChargingSignals[i].active = compare_result.min.release;
            if (compare_result.max.trigger)
                FinalShutOff::trigger();
        }
        return error;
    }
};
static ChargingHandler *ChargingTask = new ChargingHandler();

void Charging::setup(unsigned int interval, unsigned int parallel, unsigned int recover)
{
    if (parallel > 0 && parallel < 4)
        Charging::parallelBalance = parallel;
    Charging::recovertime = recover;
    taskManager.scheduleFixedRate(interval + recover, ChargingTask, TIME_MILLIS, true);
}