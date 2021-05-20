#include "pinout.h"
#include "Arduino.h"

struct pin pins[maxpins];

int hardware;

int powint(int base, int exponent)
{
  int val=base;
  for(int i=0;i<=exponent;i++)
  {
    if(i==0)
      val=1;
    else
      val=val*base;
  }
  return val;
}