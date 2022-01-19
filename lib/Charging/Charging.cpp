#include "Charging.h"
#include <TaskManagerIO.h>
#include <Signals.h>
#include <AceSorting.h>

#include "ChargingSignals.h"

using ace_sorting::shellSortKnuth;

struct ChargingSignal
{
    Signals::SignalId id;
    Signals::SignalId bu;
    float min;
    float max;
    bool active;
    float error;
};

unsigned int Charging::parallelBalance = 1;
bool Charging::active = false;
unsigned int Charging::recovertime = 0;

#define ChargingSignal(SignalID, SignalID_BU, Min, Max) {(Signals::SignalId)SignalID, SignalID_BU, Min, Max, false, 0.0},
ChargingSignal ChargingSignals[] = {ChargingSignalList};
#undef ChargingSignal

class ChargingHandler : public Executable
{
    void exec()
    {
        balance(false);
        taskManager.yieldForMicros(Charging::recovertime * 1000);
        bool lastActive = Charging::active;
        // Charging::active = Signals::GetAnalogValue(AD_Shunt) > 0.0;
        Charging::active = true;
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
        if (automatic)
        {
            for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
            {
                ChargingSignals[i].active = false;
            }
        }
        for (size_t i = 0; i < (sizeof(ChargingSignals) / sizeof(ChargingSignal)); i++)
        {
            Signals::SetDigitalValue(ChargingSignals[i].bu, ChargingSignals[i].active);
            /* Serial.print("BU");
            Serial.print(ChargingSignals[i].bu);
            Serial.print(" to ");
            Serial.println(ChargingSignals[i].active); */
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
            ChargingSignals[i].active = ChargingSignals[i].error > ChargingSignals[i].min;
            /*  Serial.print(i);
             Serial.print(" ");
             Serial.print(ChargingSignals[i].error);
             Serial.print(" ");
             Serial.print(ChargingSignals[i].min);
             Serial.print(" ");
             Serial.println(ChargingSignals[i].active); */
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