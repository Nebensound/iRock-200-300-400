#ifndef IO_H /* include guards */
#define IO_H

#include "Arduino.h"
#include "ArduinoJson.h"
#include "TaskManagerIO.h"

/* initialization function */
void readsensors();
void processsensors();
void buttonspress();

void setuphardware();



#endif /* IO_H */