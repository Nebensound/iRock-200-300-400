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
#include <Scale.h>

#ifndef UNIT_TEST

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

int n = 0;
void setup()
{

  Serial.begin(115200);
  while (!Serial)
    ;
  Pins::Init();
  Signals::Init();
  Mapping::Init();

//  Allsignals::setup(true);
  cli.setup();
  delay(2000);
  Serial.println(Signals::Name(AD_Charge));
  Serial.println(Pins::Name(PinPA1));
}

void loop()
{
  Pins::WriteDigital(PinPB15,true);
  Pins::WriteDigital(PinPB14,false);
  Pins::WriteDigital(PinPB13,true);
  Pins::WriteDigital(PinPB12,false);
  Pins::WriteDigital(PinPB11,true);
  delay(500);
  Pins::WriteDigital(PinPB15,false);
  Pins::WriteDigital(PinPB14,true);
  Pins::WriteDigital(PinPB13,false);
  Pins::WriteDigital(PinPB12,true);
  Pins::WriteDigital(PinPB11,false);
  delay(500);
  taskManager.runLoop();

  Serial.print(n++);
  Serial.print(": ");
  for (int i = 0; i < NoPin; i++) {
    if (Pins::Type((Pins::PinId)i) == AnalogInputPin) {
      Serial.print(Pins::Name((Pins::PinId)i));
      Serial.print("=");
      Serial.print(Pins::ReadAnalog((Pins::PinId)i), 4);
      Serial.print(" ");
    }
  }
  Serial.println();
}

#endif