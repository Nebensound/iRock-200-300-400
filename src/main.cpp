#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <allsignals.h>
#include <cli.h>

Allsignals signals;
Cli cli;

void setup()
{
  Serial.begin(9600);
  while (!Serial)
    ;
  signals.setup(true);
  cli.setup();
}

void loop()
{
  digitalWrite(LED1_PIN, !digitalRead(LED1_PIN));
  delay(1000);
  for (size_t i = 0; i < LastSignalID; i++)
  {
    //Serial.println(signaldataFI[i].m_name);
  }
  taskManager.runLoop();
}