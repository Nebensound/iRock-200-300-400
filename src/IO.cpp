#include "IO.h"
#include <Arduino.h>

void readsensors() {
  Serial.println("sensor");
}
void readbuttons() {
  digitalWrite(PA5, !digitalRead(PC13));
  Serial.println(!digitalRead(PC13));
}

void setuphardware() {
  // initialize the LED pin as an output:
  pinMode(PA5, OUTPUT);
  // initialize the pushbutton pin as an input:
  pinMode(PC13, INPUT);
}