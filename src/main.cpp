#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <cli.h>
#include <STM32LowPower.h>
#include <STM32RTC.h>
#include <Pins.h>
#include <Signals.h>
#include <Mapping.h>
#include <Scale.h>

#ifndef UNIT_TEST

Cli cli;
int LedStep = 0;
byte LedStrip[] = {
  0b00000000,
  0b00000001,
  0b00000010,
  0b00000100,
  0b00001000,
  0b00010000,
  0b00010001,
  0b00010010,
  0b00010100,
  0b00011000,
  0b00011001,
  0b00011010,
  0b00011100,
  0b00011101,
  0b00011110,
  0b00011111,
  0b00001111,
  0b00010111,
  0b00000111,
  0b00001011,
  0b00010011,
  0b00000011,
  0b00000101,
  0b00001001,
  0b00010001,
  0b00000001,
  0b00000010,
  0b00000100,
  0b00001000,
  0b00010000,
};

void NextStepLed() {
  byte Led = LedStrip[LedStep++];
  if (LedStep >= sizeof(LedStrip)) {
    LedStep = 0;
  }
  Pins::WriteDigital(PinPB15,Led & 0b00000001);
  Pins::WriteDigital(PinPB14,Led & 0b00000010);
  Pins::WriteDigital(PinPB13,Led & 0b00000100);
  Pins::WriteDigital(PinPB12,Led & 0b00001000);
  Pins::WriteDigital(PinPB11,Led & 0b00010000);
  Serial.println();
  Serial.println(Signals::GetDigitalValue(DB01));
  Serial.println(Signals::GetAnalogValue(CPU_TEMP));
  Serial.println();
}

void setup()
{
  Serial.begin(115200);
  while (!Serial);
  delay(2000);
  cli.setup();
  Signals::Init();
  Serial.print("Actual Mapping List: ");
  Serial.println(Mapping::ActualMap());
  taskManager.scheduleFixedRate(500,NextStepLed);
}

void loop()
{
  taskManager.runLoop();
}

#endif