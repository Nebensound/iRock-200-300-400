#include <Arduino.h>
#include <TaskManagerIO.h>
#include <ExecWithParameter.h>

// defining variables for LED1
#define LED1_EXISTS
#define LED1_PIN LED_BUILTIN
#define LED1_TYPE OUTPUT

#include <allsignals.h>
void setup()
{
  Serial.begin(9600);
  pinMode(LED1_PIN, LED1_TYPE);
  // create Task to setup hardware
  /* auto task = new ExecWithParameter<bool>(setuphardware, true);
  taskManager.execute(task); */
}

void loop()
{
  digitalWrite(LED1_PIN, !digitalRead(LED1_PIN));
  delay(1000);
  for (size_t i = 0; i < LastSignalID; i++)
  {
    Serial.println(signaldata[i].m_name);
  }
  taskManager.runLoop();
}