#ifndef COMMANDLINE_H
#define COMMANDLINE_H
#include "Arduino.h"

// Reads the Serial for new commands
void commadline();

// prints error 
void cmderror(String command, String type = "Command");

#endif // COMMANDLINE_H