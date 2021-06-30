#include "readsensor.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "setup.h"
#include <ExecWithParameter.h>

// should the read vealue be printet continuasly?
bool print = false;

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
    
    
    // Set MIN
    if (analogvalues[id].com(id) < analogvalues[id].min)
    {
        analogvalues[id].min = analogvalues[id].com(id);
    }
    // Set MAX
    if (analogvalues[id].com(id) > analogvalues[id].max)
    {
        analogvalues[id].max = analogvalues[id].com(id);
    }

    if (print)
    {
        Serial.println(analogvalues[id].print(id, true));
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
    digitalvalues[id].last = digitalvalues[id].com();
    if (print)
    {
        Serial.println(digitalvalues[id].print(id, true));
    }
    digitalWrite(LED2, HIGH);
    taskManager.scheduleOnce(
        10, []
        { digitalWrite(LED2, LOW); },
        TIME_MILLIS);
}