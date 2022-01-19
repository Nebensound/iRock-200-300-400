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

bool mainStatus = true;
bool swLoadStatus = true;

void linkButtons()
{
  if (mainStatus != Signals::GetDigitalValue(Main_Button))
  {
    mainStatus = Signals::GetDigitalValue(Main_Button);
    Signals::SetDigitalValue(Main_Relay, mainStatus);
    Signals::SetDigitalValue(Main_On, mainStatus);
  }
  if (swLoadStatus != Signals::GetDigitalValue(L_sw_Button))
  {
    mainStatus = Signals::GetDigitalValue(L_sw_Button);
    Signals::SetDigitalValue(L_sw_discon, !mainStatus);
    Signals::SetDigitalValue(L_sw_On, mainStatus);
  }
}
void setup()
{
  Cli::setup(115200, true);
  Signals::Init();
  String greet;
  greet = F("You are running, iRock OS ");
#define str(s) #s
  greet = greet + F(str(SW_VERSION));
#undef str
  greet = greet + F(" in Mapping-Mode ");
  greet = greet + Mapping::ActualMap();
  greet = greet + F("\nCmd: ");
  Serial.print(greet);
  taskManager.scheduleFixedRate(100, linkButtons);
  taskManager.yieldForMicros(5 * 1000 * 1000);
  FinalShutOf::setup(1000);
  LoadShutOf::setup(1000);
  ChargeShutOf::setup(1000);
  Charging::setup(4000, 2, 1000);
}

void loop()
{
  taskManager.runLoop();
}