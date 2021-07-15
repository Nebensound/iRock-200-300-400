#include "readsensor.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include "setup.h"
#include <ExecWithParameter.h>
#include "IO.h"
#include "lists.h"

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
            taskManager.scheduleFixedRate(10000, task, TIME_MILLIS, true);
            break;
        }
    }
}
void readsensor(byte alliosid)
{
    allios[alliosid]->update();
}