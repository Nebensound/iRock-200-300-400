#include "readsensor.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "setup.h"
#include <ExecWithParameter.h>

void readsensors()
{
    for (byte i = 0; i < numberofanaloginputs; i++)
    {
        auto task = new ExecWithParameter<byte>(readanalogsensor, i);
        taskManager.scheduleFixedRate(30000, task, TIME_MILLIS, true);
    }
    for (byte i = 0; i < numberofdigitalinputs; i++)
    {
        auto task = new ExecWithParameter<byte>(readdigitalsensor, i);
        taskManager.scheduleFixedRate(30000, task, TIME_MILLIS, true);
    }
}

void readanalogsensor(byte id)
{
    // Read analog values
    if (analoginputs[id].pin != PNUM_NOT_DEFINED)
    {
        analogvalues[id].raw = analogRead(analoginputs[id].pin);
        if (analoginputs[id].gain > 0)
        {
            analogvalues[id].com = ((((analogvalues[id].raw * powint(10, DIGETS) * 3.3) / (powint(2, ANALOGRESULUTION) - 1))) / analoginputs[id].gain) * cals[id].factor + cals[id].offset;
        }
        else if (analoginputs[id].gain == 0)
        {
            analogvalues[id].com = ((analogvalues[id].raw * powint(10, DIGETS) * 3.3) / (powint(2, ANALOGRESULUTION) - 1)) * cals[id].factor + cals[id].offset;
        }
        else
        {
            analogvalues[id].com = ((((analogvalues[id].raw * powint(10, DIGETS) * 3.3) / (powint(2, ANALOGRESULUTION) - 1))) * (-1 * analoginputs[id].gain)) * cals[id].factor + cals[id].offset;
        }
        // Set MIN
        if (analogvalues[id].com < analogvalues[id].min)
        {
            analogvalues[id].min = analogvalues[id].com;
        }
        // Set MAX
        if (analogvalues[id].com > analogvalues[id].max)
        {
            analogvalues[id].max = analogvalues[id].com;
        }

        Serial.println(analogvalues[id].print(analogvalues[id].com, analoginputs[id].name));
        digitalWrite(LED1, HIGH);
        taskManager.scheduleOnce(
            10, []
            { digitalWrite(LED1, LOW); },
            TIME_MILLIS);
    }
}

void readdigitalsensor(byte id)
{
    if (digitalinputs[id].pin != PNUM_NOT_DEFINED)
    {
        digitalvalues[id].raw = digitalRead(digitalinputs[id].pin);
        digitalvalues[id].last = digitalvalues[id].com;
        switch (digitalvalues[id].raw)
        {
        case LOW:
            digitalvalues[id].com = false;
            break;
        case HIGH:
            digitalvalues[id].com = true;
            break;

        default:
            break;
        }
        Serial.println(digitalvalues[id].print(digitalvalues[id].com, digitalinputs[id].name));
        digitalWrite(LED2, HIGH);
        taskManager.scheduleOnce(
            10, []
            { digitalWrite(LED2, LOW); },
            TIME_MILLIS);
    }
}