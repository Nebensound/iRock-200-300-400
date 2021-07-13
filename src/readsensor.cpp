#include "readsensor.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "setup.h"
#include <ExecWithParameter.h>

// should the read vealue be printet continuasly?
bool print = true;

// Time to repeat analog reads
unsigned int timeanalog = 1000;

// Time to repeat digital reads
unsigned int timedigital = timeanalog / 1;

void readsensors()
{
    /* // Sceduale apropiate tasks
    for (byte i = 0; i < AnalogInputNumbersEnd; i++)
    {
        if (analoginputs[i].pin != PNUM_NOT_DEFINED)
        {
            auto task = new ExecWith2Parameters<byte, bool>(readanalogsensor, i, print);
            taskManager.scheduleFixedRate(timeanalog, task, TIME_MILLIS, true);
        }
    }
    for (byte i = 0; i < DigitalInputNumbersEnd; i++)
    {
        if (digitalinputs[i].pin != PNUM_NOT_DEFINED)
        {
            auto task = new ExecWith2Parameters<byte, bool>(readdigitalsensor, i, print);
            taskManager.scheduleFixedRate(timedigital, task, TIME_MILLIS, true);
        }
    }  */
}

// Read analog values
void readanalogsensor(byte id, bool print)
{
   /*  // read raw values
    analoginputs[id].setvalue(analogRead(analoginputs[id].pin));
    if (print)
    {
        Serial.println(analoginputs[id].printvalue());
    }
    digitaloutputs[LED1].blink(10); */
}

// read digital values
void readdigitalsensor(byte id, bool print)
{
   /*  // read raw value
    digitalinputs[id].values.setvalue(digitalRead(digitalinputs[id].pin));
    if (print)
    {
       Serial.println(digitalinputs[id].printvalue());
    }
    digitaloutputs[LED2].blink(10); */
}