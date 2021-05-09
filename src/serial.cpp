#include "serial.h"

// Stores the menue you are in. 0 mean menue it self.
int menuelevel[] = {0,0};

// Reads Serial to make interaction with menue possible.
void readserial() {
    String command; // for incoming serial data
    // send data only when you receive data:
    if (Serial.available() > 0) {
        // read the incoming byte:
        command = Serial.readStringUntil('\n');
        menue(menuelevel, command);
    }
}

// Runs the apropriate function for the menue item.
void menue(int menuelevel[], String command) {
    switch (menuelevel[0])
    {
    case 0:
        if (command=="help") {
            menueHelp();
        } else if (command=="config") {
            menuelevel[0]=2;
            menueConfig(menuelevel,command);
        } else if (command=="read") {
            menuelevel[0]=3;
            menueRead(menuelevel,command);
        } else {
            Serial.println("\""+command+"\" is not a valid command. Try again or use \"help\".");
        }
        break;
    
    default:
        Serial.println("An unknown error ocured.");
        break;
    }
}
void menueHelp() {
    Serial.println("Welcome to iRock. Use help in every sub-menue as needed. You can use the following commands: help, config and read.");
}
void menueConfig(int menuelevel[], String command) {
    Serial.println("Configuration: You can use the following commands: help.");
}
void menueRead(int menuelevel[], String command) {
    Serial.println("Read Sensor Data: You can use the following commands: help.");
}