#include "IO.h"
#include <Arduino.h> /* we need arduino functions to implement this */

void blink(int duration, unsigned long time) {
  digitalWrite(LED_BUILTIN, HIGH);   // turn the LED on (HIGH is the voltage level)
  delay(duration);                       // wait for a second
  digitalWrite(LED_BUILTIN, LOW);    // turn the LED off by making the voltage LOW 
}