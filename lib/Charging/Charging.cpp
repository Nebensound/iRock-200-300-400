#include "Charging.h"
#include <TaskManagerIO.h>
#include <Signals.h>

#include "ChargingSignals.h"

struct ChargingSignal
{
    Signals::SignalId id;
    Signals::SignalId bu;
    float min;
    float absolutmax;
    bool active;
    float error;
};

unsigned int Charging::parallelBalace = 1;
bool Charging::active = false;

#define ChargingSignal(SignalID, SignalID_BU, Min, Max, Absolutmax) {(Signals::SignalId)SignalID, SignalID_BU, Min, Absolutmax, false, 0.0},
ChargingSignal ChargingSignals[] = {ChargingSignalList};
#undef ChargingSignal

int comparefloat(const void *a, const void *b)
{
    return (*(float *)a - *(float *)b);
}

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
     * @brief evaluates and triggers final shut of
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
        std::array<float, sizeof(ChargingSignals) / sizeof(ChargingSignal)> errors;
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            errors[i] = ChargingSignals[i].error;
            ChargingSignals[i].active = false;
        }
        std::sort(errors.begin(), errors.end(), std::greater<float>());
        int activeBalancers = 0;
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            if (Signals::GetAnalogValue(ChargingSignals[i].id) > ChargingSignals[i].absolutmax && activeBalancers < 3)
            {
                activeBalancers++;
                ChargingSignals[i].active = true;
            }
        }
        for (size_t i = (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i > 0; i--)
        {
            for (size_t j = 0; j < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); j++)
            {
                if (errors[i] > ChargingSignals[j].min && errors[i] == ChargingSignals[j].error && activeBalancers < Charging::parallelBalace)
                {
                    activeBalancers++;
                    ChargingSignals[j].active = true;
                }
            }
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