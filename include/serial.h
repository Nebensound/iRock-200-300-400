#ifndef serial_H /* include guards */
#define serial_H

#include "Arduino.h"
#include "ArduinoJson.h"
#include "TaskManagerIO.h"

// Read serial listens on th Serial to make the menue work.
void readserial();
//creates menue
void menue          (int menuelevel[] = 0, String command = "");
void menueHelp      ();
void menueConfig    (int menuelevel[] = 0, String command = "");
void menueRead      (int menuelevel[] = 0, String command = "");


#endif /* serial_H */