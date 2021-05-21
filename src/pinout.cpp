#include "pinout.h"
#include "Arduino.h"

struct pin pins[maxpins];

byte hardware;

int powint(int base, int exponent)
{
  int val=base;
  for(byte i=0;i<=exponent;i++)
  {
    if(i==0)
      val=1;
    else
      val=val*base;
  }
  return val;
}