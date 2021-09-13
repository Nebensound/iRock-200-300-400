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
        auto print = new ExecWithParameter<byte>(printsensor, i);
        auto read = new ExecWithParameter<byte>(readsensor, i);
        switch (allios[i]->gettype())
        {
        case analoginput:
            taskManager.scheduleFixedRate(200, read, TIME_MILLIS, true);
            taskManager.scheduleFixedRate(10000, print, TIME_MILLIS, true);
            break;
        case digitalinput:
            taskManager.scheduleFixedRate(100, read, TIME_MILLIS, true);
            taskManager.scheduleFixedRate(10000, print, TIME_MILLIS, true);
            break;
        }
    }
}
void readsensor(byte alliosid)
{

    allios[alliosid]->update();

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
void printsensor(byte alliosid)
{
    if (alliosid == MP_C1ID || alliosid == MP_C2ID || alliosid == MP_C3ID || alliosid == MP_C4ID)
    {
        allios[alliosid]->print();
    }
}