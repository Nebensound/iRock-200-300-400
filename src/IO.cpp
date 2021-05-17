#include "IO.h"
#include "Arduino.h"
#include "TaskManagerIO.h"

void readsensors() {
  //Serial.println("read sensor");
  taskManager.scheduleOnce(500, processsensors);
}

void processsensors() {
  //Serial.println("prosess sensor");
}

void buttonspress() {
  digitalWrite(PA5, !digitalRead(PC13));
  //Serial.println(!digitalRead(PC13));
}

void setuphardware() {
  // initialize the LED pin as an output:
  pinMode(PA5, OUTPUT);
  // initialize the pushbutton pin as an input:
  pinMode(PC13, INPUT);
}