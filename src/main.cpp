#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <allsignals.h>
#include <cli.h>
#include <STM32LowPower.h>
#include <STM32RTC.h>
#include <definitions.h>

Cli cli;
byte digits = DIGITS;

void printtoserial()
{
  Allsignals::print(MP_C1SignalID);
  Allsignals::print(MP_C2SignalID);
  Allsignals::print(MP_C3SignalID);
  Allsignals::print(MP_C4SignalID);
}

void setup()
{
  Serial.begin(9600);
  while (!Serial)
    ;
  Allsignals::setup(true);
  cli.setup();
  LowPower.begin();
  // LowPower.enableWakeupFrom(&Serial, loop);

  Allsignals::blink(LED1SignalID, 1000, true);
  taskManager.yieldForMicros(10 * 1000);
  Allsignals::blink(LED2SignalID, 1000, false);
  taskManager.yieldForMicros(10 * 1000);
  Allsignals::blink(LED3SignalID, 1000, false);
  taskManager.yieldForMicros(10 * 1000);
  Allsignals::blink(LED4SignalID, 1000, false);
  taskManager.yieldForMicros(10 * 1000);
  taskManager.scheduleFixedRate(500, printtoserial);
}

void loop()
{
  taskManager.runLoop();
  /* int millisDelay = (taskManager.microsToNextTask() / 1000UL);
  if (millisDelay > 100)
  {
    Serial.println(millisDelay);
    delay(10);
    // LowPower.idle(millisDelay - 20);
    // LowPower.sleep(millisDelay - 10);
    LowPower.deepSleep(millisDelay - 30);
    // LowPower.shutdown(millisDelay - 10);
  } */
}
