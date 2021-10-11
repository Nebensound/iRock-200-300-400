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

void printtoserial()
{
  /* Allsignals::print(MP_C1SignalID, RAW);
  Allsignals::print(MP_C2SignalID, RAW);
  Allsignals::print(MP_C3SignalID, RAW);
  Allsignals::print(MP_C4SignalID, RAW); */

  Allsignals::print(AD_ShuntSignalID, MEAN);

  /*Allsignals::print(AD_LoadSignalID, RAW);
  Allsignals::print(AD_Load_swSignalID, RAW);
  Allsignals::print(MP_ChargeSignalID, RAW);
  Allsignals::print(MP_Batt_USignalID, RAW);
  Allsignals::print(MP_Load_USignalID, RAW);
  Allsignals::print(MP_Load_sw_USignalID, RAW); */
}

void setup()
{

  Serial.begin(9600);
  while (!Serial)
    ;
//  Allsignals::setup(true);
  cli.setup();
//  LowPower.begin();
  // LowPower.enableWakeupFrom(&Serial, loop);

//  Allsignals::blink(LED1SignalID, 1000, true);
  Mapping::Init();
  Serial.println(Signals::Name(AD_Charge));
  Serial.println(Pins::Name(PinPA1));
  pinMode(LED1_PIN, OUTPUT);
}

void loop()
{
//  Allsignals::write(GPO_ChargeSignalID, Allsignals::read(Main_SwitchSignalID, false));
//  Allsignals::write(GPO_LoadSignalID, Allsignals::read(Load_switched_SwitchSignalID, false));
//  Allsignals::write(GPO_Load_swSignalID, Allsignals::read(GPI_3SignalID, false));

//  Allsignals::write(BU_C1SignalID, Allsignals::read(DIP1SignalID, false));
//  Allsignals::write(BU_C2SignalID, Allsignals::read(DIP2SignalID, false));
//  Allsignals::write(BU_C3SignalID, Allsignals::read(DIP3SignalID, false));
//  Allsignals::write(BU_C4SignalID, Allsignals::read(GPI_4SignalID, false));

digitalWrite(LED1_PIN, HIGH);
delay(1000);
digitalWrite(LED1_PIN, LOW);
delay(1000);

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
