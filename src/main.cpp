#include <Arduino.h>
#include "TaskManagerIO.h"
#include "main.h"
#include "setup.h"
#include <EEPROM.h>
#include "variant_iRock_v1.h"
#include "variant_iRock_v1_1.h"

void setup()
{
  // create Task to setup hardware
  taskManager.execute(setuphardware);
}

void loop()
{
  taskManager.runLoop();
}

// Function used to produce the floats
int powint(int base, int exponent)
{
    int val = base;
    for (byte i = 0; i <= exponent; i++)
    {
        if (i == 0)
            val = 1;
        else
            val = val * base;
    }
    return val;
}