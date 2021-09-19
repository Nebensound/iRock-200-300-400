#include <Arduino.h>
#include "TaskManagerIO.h"
#include "general.h"
#include "setup.h"
#include <ExecWithParameter.h>
#include <cli.h>

Cli cli;

void setup()
{
  // create Task to setup hardware
  auto task = new ExecWithParameter<bool>(setuphardware, true);
            taskManager.execute(task);

  cli.setup();

}

void loop()
{
  taskManager.runLoop();
}