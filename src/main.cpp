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
  Allsignals::print(MP_C1SignalID, MEAN);
  Allsignals::print(MP_C2SignalID, MEAN);
  Allsignals::print(MP_C3SignalID, MEAN);
  Allsignals::print(MP_C4SignalID, MEAN);

  //Allsignals::print(AD_ShuntSignalID, MEAN);

  Allsignals::print(Main_SwitchSignalID, RAW);
  Allsignals::print(Load_switched_SwitchSignalID, RAW);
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
  Allsignals::setup(true);
  cli.setup();
  LowPower.begin();
  // LowPower.enableWakeupFrom(&Serial, loop);

  Allsignals::blink(LED1SignalID, 1000, false);
  Allsignals::blink(LED2SignalID, 1000, false);
  Allsignals::blink(LED3SignalID, 1000, false);
  Allsignals::blink(LED4SignalID, 1000, true);
  Allsignals::blink(MR_OnSignalID, 500, false);
  taskManager.scheduleFixedRate(500, printtoserial);

  //Allsignals::write(BU_C2SignalID, true);
  //Allsignals::write(GPO_LoadSignalID, true);
  //Allsignals::write(GPO_Load_swSignalID, true);

  //Allsignals::write(GPO_ChargeSignalID, true);
  //Allsignals::write(GPO_LoadSignalID, true);
  //Allsignals::write(GPO_Load_swSignalID, true);
}

void loop()
{
  Allsignals::write(GPO_ChargeSignalID, Allsignals::read(Main_SwitchSignalID, false));
  Allsignals::write(GPO_LoadSignalID, Allsignals::read(Load_switched_SwitchSignalID, false));
  //Allsignals::write(GPO_Load_swSignalID, Allsignals::read(GPI_3SignalID, false));

  Allsignals::write(BU_C1SignalID, Allsignals::read(DIP1SignalID, false));
  Allsignals::write(BU_C2SignalID, Allsignals::read(DIP2SignalID, false));
  Allsignals::write(BU_C3SignalID, Allsignals::read(DIP3SignalID, false));
  Allsignals::write(BU_C4SignalID, Allsignals::read(GPI_4SignalID, false));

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
