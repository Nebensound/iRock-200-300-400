#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>
#include <cli.h>

#if !defined(ARDUINO_IROCK_V1) && !defined(ARDUINO_IROCK_V1_1) && !defined(ARDUINO_IROCK_V2)
// defining variables for LED1
#define LED1_EXISTS
#define LED1_PIN LED_BUILTIN
#define LED1_TYPE OUTPUT
#endif

Cli cli;

#include <allsignals.h>
void setup()
{
  Serial.begin(9600);
  pinMode(LED1_PIN, LED1_TYPE);
  // create Task to setup hardware
  /* auto task = new ExecWithParameter<bool>(setuphardware, true);
  taskManager.execute(task); */

  cli.setup();
}

void loop()
{
  digitalWrite(LED1_PIN, !digitalRead(LED1_PIN));
  delay(1000);
  for (byte i = 0; i < LastSignalID; i++)
  {
    Serial.println(signaldataFI[i].m_name);
  }
  for (byte i = 0; i < LastSignalID; i++)
  {
    Serial.println(signaldataFL[i].value.analog.m_raw);
  }
  taskManager.runLoop();
}