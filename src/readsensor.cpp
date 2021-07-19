#include "readsensor.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "setup.h"
#include <ExecWithParameter.h>
#include "IO.h"
#include "lists.h"
#include "data.h"

void readsensors()
{
    // Sceduale apropiate tasks
    for (byte i = 0; allios[i] != NULL; i++)
    {
        switch (allios[i]->gettype())
        {
        case analoginput:
        case digitalinput:
            auto task = new ExecWithParameter<byte>(readsensor, i);
            taskManager.scheduleFixedRate(1000, task, TIME_MILLIS, true);
            break;
        }
    }
}
void readsensor(byte alliosid)
{
    
    allios[alliosid]->update();
    if (alliosid == MP_C1ID)
    {
        allios[alliosid]->print();
        Serial.println(__LL_ADC_CALC_VREFANALOG_VOLTAGE(analogRead(AVREF), LL_ADC_RESOLUTION_12B));
    }
    switch (allios[alliosid]->gettype())
    {
    case analoginput:
#if LED1_EXISTS == true
        LED1.blink(10);
#endif
        break;
    case digitalinput:
#if LED2_EXISTS == true
        LED2.blink(10);
#endif
        break;

    default:
        break;
    }
}