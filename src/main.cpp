#include <Arduino.h>
#include "TaskManagerIO.h"
#include "main.h"
#include "setup.h"
#include <EEPROM.h>

void setup()
{
  // create Task to setup hardware
  taskManager.execute(setuphardware);
}

void loop()
{
  taskManager.runLoop();
}