#include "Charging.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "ChargingSignals.h"

struct ChargingSignal
{
    Signals::SignalId id;
    Signals::SignalId bu;
    float min;
    float max;
    bool active;
    float error;
};

unsigned int Charging::parallelBalace = 1;
bool Charging::active = false;

#define ChargingSignal(SignalID, SignalID_BU, Min, Max) {(Signals::SignalId)SignalID, SignalID_BU, Min, Max, false, 0.0},
ChargingSignal ChargingSignals[] = {ChargingSignalList};
#undef ChargingSignal

class ChargingHandler : public Executable
{
    void exec()
    {
        bool lastActive = Charging::active;
        Charging::active = Signals::GetAnalogValue(AD_Shunt) > 0.0;
        if (Charging::active)
        {
            evaluate();
            balance();
        }
        if (!Charging::active && lastActive != Charging::active)
        {
            for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
            {
                ChargingSignals[i].active = false;
            }
            balance();
        }
    };

    /**
     * @brief triggers the set balancers
     *
     */
    void balance()
    {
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
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            ChargingSignals[i].error = Signals::GetAnalogValue(ChargingSignals[i].id);
            batvoltage = batvoltage + ChargingSignals[i].error;
        }
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            ChargingSignals[i].error = ChargingSignals[i].error - (batvoltage / (sizeof(ChargingSignals) / sizeof(ChargingSignal)));
            ChargingSignals[i].active = false;
        }
        size_t activeBalancer[Charging::parallelBalace];
        for (size_t i = 0; i < (sizeof(activeBalancer) / sizeof(size_t)); i++)
        {
            activeBalancer[i] = 0;
            for (size_t j = 0; j < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); j++)
            {
                if (i == 0)
                {
                    if (ChargingSignals[j].error > ChargingSignals[activeBalancer[i]].error)
                        activeBalancer[i] = j;
                }
                else
                {
                    if (ChargingSignals[j].error > ChargingSignals[activeBalancer[i]].error && ChargingSignals[j].error < ChargingSignals[activeBalancer[i - 1]].error)
                        activeBalancer[i] = j;
                }
                ChargingSignals[j].active = false;
            }
            ChargingSignals[activeBalancer[i]].active = true;
        }
        return error;
    }
};
static ChargingHandler *ChargingTask = new ChargingHandler();

void Charging::setup(unsigned int interval, unsigned int parallel)
{
    if (parallel > 0 && parallel < 4)
        Charging::parallelBalace = parallel;
    taskManager.scheduleFixedRate(interval, ChargingTask, TIME_MILLIS, true);
}