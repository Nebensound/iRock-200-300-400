#include "commandline/read.h"
#include "Arduino.h"
#include "pinout.h"

void cmdread(String command) {
    // Divide command by location of the first " "
    String thiscommand = command.substring(0, command.indexOf(' '));
    String newcommand = command.substring(command.indexOf(' ') +1 , command.length());
    if (thiscommand == "Button") {
        Serial.println(digitalRead(PC13));
        Serial.println(digitalRead(pins[0].pin));
    }
}