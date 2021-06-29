#include "readsensor.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "setup.h"
#include <ExecWithParameter.h>

// should the read vealue be printet continuasly?
bool print = true;

// Time to repeat analog reads
unsigned int timeanalog = 10000;

// Time to repeat digital reads
unsigned int timedigital = timeanalog / 10;

void readsensors()
{
    // Sceduale apropiate tasks
    for (byte i = 0; i < numberofanaloginputs; i++)
    {
        if (analoginputs[i].pin != PNUM_NOT_DEFINED)
        {
            auto task = new ExecWith2Parameters<byte, bool>(readanalogsensor, i, print);
            taskManager.scheduleFixedRate(timeanalog, task, TIME_MILLIS, true);
        }
    }
    for (byte i = 0; i < numberofdigitalinputs; i++)
    {
        if (digitalinputs[i].pin != PNUM_NOT_DEFINED)
        {
            auto task = new ExecWith2Parameters<byte, bool>(readdigitalsensor, i, print);
            taskManager.scheduleFixedRate(timedigital, task, TIME_MILLIS, true);
        }
    }
}

// Read analog values
void readanalogsensor(byte id, bool print)
{
    // read raw values
    analogvalues[id].raw = analogRead(analoginputs[id].pin);
    // set .com (real) values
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

    if (print)
    {
        Serial.println(analogvalues[id].print(analogvalues[id].com, analoginputs[id].name));
    }
    digitalWrite(LED1, HIGH);
    taskManager.scheduleOnce(
        10, []
        { digitalWrite(LED1, LOW); },
        TIME_MILLIS);
}

// read digital values
void readdigitalsensor(byte id, bool print)
{
    // read raw value
    digitalvalues[id].raw = digitalRead(digitalinputs[id].pin);
    // set last value
    digitalvalues[id].last = digitalvalues[id].com;
    // set .com (real) value
    if (digitalvalues[id].raw == LOW)
    {
        digitalvalues[id].com = false;
    }
    if (digitalvalues[id].raw == HIGH)
    {
        digitalvalues[id].com = true;
    }
    if (print)
    {
        Serial.println(digitalvalues[id].print(digitalvalues[id].com, digitalinputs[id].name));
    }
    digitalWrite(LED2, HIGH);
    taskManager.scheduleOnce(
        10, []
        { digitalWrite(LED2, LOW); },
        TIME_MILLIS);
}