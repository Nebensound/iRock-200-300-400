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

bool mainStatus;
bool swloadStatus;

void linkButtons()
{
  if (mainStatus != Signals::GetDigitalValue(Main_Button))
  {
    mainStatus = Signals::GetDigitalValue(Main_Button);
    Signals::SetDigitalValue(Main_Relay, mainStatus);
    Signals::SetDigitalValue(Main_On, mainStatus);
  }
  if (swloadStatus != Signals::GetDigitalValue(L_sw_Button))
  {
    mainStatus = Signals::GetDigitalValue(L_sw_Button);
    Signals::SetDigitalValue(L_sw_discon, !mainStatus);
    Signals::SetDigitalValue(L_sw_On, mainStatus);
  }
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
  swloadStatus = Signals::GetDigitalValue(L_sw_Button);
  mainStatus = Signals::GetDigitalValue(Main_Button);
  taskManager.scheduleFixedRate(200, linkButtons);
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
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
  // Charging::setup(10000, 1);
  Serial.print("Free Memory: ");
  Serial.println(freeMemory());
}

void loop()
{
  taskManager.runLoop();
}