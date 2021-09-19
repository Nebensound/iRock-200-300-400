#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <allsignals.h>
void setup()
{
  // create Task to setup hardware
  /* auto task = new ExecWithParameter<bool>(setuphardware, true);
  taskManager.execute(task); */
}

void loop()
{
  taskManager.runLoop();
}