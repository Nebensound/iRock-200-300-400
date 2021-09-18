#include <Arduino.h>
#include "TaskManagerIO.h"
#include "general.h"
#include "setup.h"
#include <ExecWithParameter.h>

void setup()
{
  // create Task to setup hardware
  auto task = new ExecWithParameter<bool>(setuphardware, true);
  taskManager.execute(task);
}

void loop()
{
  taskManager.runLoop();
}

INPUT_ANALOG