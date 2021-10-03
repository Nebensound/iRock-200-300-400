#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <allsignals.h>
#include <cli.h>
#include <STM32LowPower.h>
#include <STM32RTC.h>
#include <main.h>
#include <Pins.h>
#include <Signals.h>
#include <Mapping.h>

Cli cli;
byte digits = DIGITS;

void setup()
{
  Serial.begin(9600);
  while (!Serial)
    ;
  Allsignals::setup(true);
  cli.setup();
  LowPower.begin(); /*
  LowPower.enableWakeupFrom(&Serial, loop); */

  Allsignals::blink(LED1SignalID, 1000, true);
  Mapping::Init();
  Serial.println(Signals::Name(AD_Charge));
  Serial.println(Pins::Name(PinATEMP));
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