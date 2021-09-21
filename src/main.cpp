#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <allsignals.h>
#include <cli.h>

#if !defined(ARDUINO_IROCK_V1) && !defined(ARDUINO_IROCK_V1_1) && !defined(ARDUINO_IROCK_V2)
// defining variables for LED1
#define LED1_EXISTS
#define LED1_PIN LED_BUILTIN
#define LED1_TYPE OUTPUT
#endif

Allsignals signals;
Cli cli;

void setup()
{
  Serial.begin(9600);
  while (!Serial)
    ;
  signals.setup();
  cli.setup();
}

void loop()
{
  digitalWrite(LED1_PIN, !digitalRead(LED1_PIN));
  delay(1000);
  for (size_t i = 0; i < LastSignalID; i++)
  {
    Serial.println(signaldataFI[i].m_name);
  }
  taskManager.runLoop();
}