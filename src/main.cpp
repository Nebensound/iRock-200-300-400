#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <allsignals.h>
#include <cli.h>
#include <STM32LowPower.h>
#include <STM32RTC.h>

#define DIGITS 3

//Cli cli;‚
byte digits = DIGITS;

void setup()
{
  Serial.begin(9600);
  while (!Serial)
    ;
  Allsignals::setup(true);
  //cli.setup();
  LowPower.begin(); /* 
  LowPower.enableWakeupFrom(&Serial, loop); */
  auto task_blink = new ExecWith2Parameters<SignalID, unsigned int>(Allsignals::blink, LED1SignalID, 1000);
  taskManager.scheduleFixedRate(2000, task_blink);
}

void loop()
{
  taskManager.runLoop();
  int millisDelay = (taskManager.microsToNextTask() / 1000UL);
  if (millisDelay > 100)
  {
    Serial.println(millisDelay);
    delay(10);
    LowPower.idle(millisDelay - 10);
    // LowPower.sleep(millisDelay - 10);
    // LowPower.deepSleep(millisDelay - 10);
    // LowPower.shutdown(millisDelay - 10);
  }
}