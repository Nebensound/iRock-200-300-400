#ifndef serial_H /* include guards */
#define serial_H

#include "Arduino.h"
#include "ArduinoJson.h"
#include "TaskManagerIO.h"

// Read serial listens on th Serial to make the menue work.
void readserial();
// Stores the main menue you are in. 0 mean main manue it self.
int mainmenue = 0;
// Stores the sub menue you are in. 0 mean sub manue it self.
int submenue =0;

//creates menue
void menue(int hauptmenue = 0, int untermenue = 0, String befehl = "");


#endif /* serial_H */