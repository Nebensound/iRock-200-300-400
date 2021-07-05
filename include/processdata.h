#ifndef PROCESSDATA_H
#define PROCESSDATA_H
#include <Arduino.h>

// Time to repeat button prossedure
extern unsigned int timebutton;

// Time to repeat status prossedure
extern unsigned int timestatus;

// Time to repeat status prossedure
extern unsigned int timebalancer;

// initialization function
void processdata();
void checkbutton();
void definestatus();
void controlcharging();

#endif // PROCESSDATA_H