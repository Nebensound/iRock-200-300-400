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
#include <Utility.h>

#ifndef UNIT_TEST

void setup()
{
  Cli::setup(115200, true);
#define str(s) #s
  Serial.print(F("You are running, "));
  Serial.print(F(str(SW_VERSION)));
  Serial.println(F(", of iRock OS !\nYou may use any of the following commands:"));
#undef str
  Serial.println(cli.toString());
  Serial.print("Free Memory (Start): ");
  Serial.println(freeMemory());
  Signals::Init();
  Serial.print("Actual Mapping List: ");
  Serial.println(Mapping::ActualMap());
  //taskManager.scheduleFixedRate(500, NextStepLed);
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  Store::setup();
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  Mapping::ClearMap();
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
  Serial.println("********");
  FinalShutOf::setup(1000);
  LoadShutOf::setup(1000);
  SQ15x16 X = 12345.6789012;
  Serial.println(Utility::FormatSQ15x16(X, 3));
  X = -12349.99012;
  Serial.println(Utility::FormatSQ15x16(X, 4));
  Serial.println(Utility::FormatSQ15x16(X, 3));
  Serial.println(Utility::FormatSQ15x16(X, 2));
  Serial.println(Utility::FormatSQ15x16(X, 1));
  Serial.println(Utility::FormatSQ15x16(X, 0));
}

void loop()
{
  taskManager.runLoop();
}

#endif
