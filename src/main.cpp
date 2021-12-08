#include "main.h"
#include <Arduino.h>
#include <TaskManagerIO.h>
#include <MemoryFree.h>
#include <Pins.h>
#include <Signals.h>
#include <Mapping.h>
#include <Scale.h>
#include <PersistentStorage.h>
#include <Cli.h>
#include <FinalShutOf.h>
#include <LoadShutOf.h>
#include <ChargeShutOf.h>
#include <Charging.h>

#ifndef UNIT_TEST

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

void PrintAnalogValue(Signals::SignalId Id)
{
  Serial.print("Signal ");
  Serial.print(Signals::Name(Id));
  Serial.print(": ");
  Serial.print(Signals::GetAnalogLast(Id), 4);
  Serial.print("  Avg: ");
  Serial.print(Signals::GetAnalogValue(Id), 4);
  Serial.print("  Min: ");
  Serial.print(Signals::GetAnalogMin(Id), 4);
  Serial.print("  Max: ");
  Serial.println(Signals::GetAnalogMax(Id), 4);
}

void PrintDigitalValue(Signals::SignalId Id)
{
  Serial.print("Signal ");
  Serial.print(Signals::Name(Id));
  Serial.print(": ");
  Serial.println(Signals::GetDigitalValue(Id));
}

void NextStepLed()
{
  byte Led = LedStrip[LedStep++];
  if (LedStep >= sizeof(LedStrip))
  {
    LedStep = 0;
  }
#ifdef IROCK_V1_1
  Pins::WriteDigital(PinPB15, Led & 0b00000001);
  Pins::WriteDigital(PinPB14, Led & 0b00000010);
  Pins::WriteDigital(PinPB13, Led & 0b00000100);
  Pins::WriteDigital(PinPB12, Led & 0b00001000);
  Pins::WriteDigital(PinPB11, Led & 0b00010000);
#endif
#ifdef IROCK_V2
  Pins::WriteDigital(PinPB4, Led & 0b00000001);
  Pins::WriteDigital(PinPB3, Led & 0b00000010);
  Pins::WriteDigital(PinPD2, Led & 0b00000100);
  Pins::WriteDigital(PinPC12, Led & 0b00001000);
#endif
  /* Serial.println();
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  PrintAnalogValue(CPU_TEMP);
  PrintAnalogValue(VREF_INT);
  PrintAnalogValue(MP_C1);
  PrintAnalogValue(MP_C2);
  PrintAnalogValue(MP_C3);
  PrintAnalogValue(MP_C4);
  PrintDigitalValue(DB01); */
}

void setup()
{
  Cli::setup(115200, true);
#define str(s) #s
  Serial.print(F("You are running, "));
  Serial.print(F(str(SW_VERSION)));
  Serial.println(F(", of iRock OS! \nYou may use any of the following commands:"));
#undef str
  Serial.println(cli.toString());
  Serial.print("Free Memory (Start): ");
  Serial.println(freeMemory());

  Store::setup();
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  Serial.println("");
  Signals::Init();
  Serial.print("Actual Mapping List: ");
  Serial.println(Mapping::ActualMap());
  // taskManager.scheduleFixedRate(500, NextStepLed);
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  Serial.println(Pins::Name(Mapping::GetPin(C_On, 0)));
  Serial.println(Pins::Name(Mapping::GetPin(C_On, 1)));
  Serial.println(Pins::Name(Mapping::GetPin(C_On, 2)));
  Serial.println(Pins::Name(Mapping::GetPin(C_On, 3)));
  /*
  Serial.println("**** Dyn-Map ****");
  for (unsigned int n = 0; n < Mapping::MaxDynamicMappings; n++)
  {
    if (Mapping::MappedSignal(1, n) != NoSignal)
    {
      Serial.print("Signal: ");
      Serial.print(Signals::Name(Mapping::MappedSignal(0, n)));
      Serial.print(" Pin: ");
      Serial.println(Pins::Name(Mapping::MappedPin(0, n)));
    }
  }
  Serial.println("********");

  Mapping::ClearMap();
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  Serial.print("AddPin: ");
  Serial.println(Mapping::AddPin(DB01, PinPH0));
  Serial.println("**** Dyn-Map ****");
  for (unsigned int n = 0; n < Mapping::MaxDynamicMappings; n++)
  {
    if (Mapping::MappedSignal(0, n) != NoSignal)
    {
      Serial.print("Signal: ");
      Serial.print(Signals::Name(Mapping::MappedSignal(0, n)));
      Serial.print(" Pin: ");
      Serial.println(Pins::Name(Mapping::MappedPin(0, n)));
    }
  } */
  Serial.println("********");
  FinalShutOf::setup(1000);
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  LoadShutOf::setup(1000);
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  ChargeShutOf::setup(1000);
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  Charging::setup(10000, 1);
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
}

void loop()
{
  taskManager.runLoop();
}

#endif