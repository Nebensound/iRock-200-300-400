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
        //taskManager.scheduleFixedRate(time, &(allios[i]->update), TIME_MILLIS, true);
            break;

        default:
            break;
        }
    }
}
