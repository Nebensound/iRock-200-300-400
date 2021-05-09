#include "serial.h"

// Human readable Argumentes for menuelevels.
enum menuelevelnames{main = 0, help = 1, config, read, end, write};

// Stores the menue you are in. menuelevelnames translates the number to human readabel argumentes.
int menuelevel[3] = {help,main};

// Reads Serial to make interaction with menue possible.
void readserial() {
    String command; // for incoming serial data
    // send data only when you receive data:
    if (Serial.available() > 0) {
        // read the incoming byte:
        command = Serial.readStringUntil('\n');
        menue(menuelevel, command);
    }
    if (menuelevel[0]== help) {
        menue(menuelevel, command);
    }
}

// Runs the apropriate function for the menue item.
void menue(int menuelevel[], String command) {
    switch (menuelevel[0])
    {
    case main:
        if (command=="help") {
            menueHelp(menuelevel);
        } else if (command=="config") {
            menuelevel[0]=config;
            menuelevel[1]=main;
            menueHelp(menuelevel);
        } else if (command=="read") {
            menuelevel[0]=read;
            menueHelp(menuelevel);
        } else {
            Serial.println("\""+command+"\" is not a valid command. Try again or use \"help\".");
        }
        break;
    case help:
        menueHelp(menuelevel);
        menuelevel[0]=main;
        break;
    case config:
        if (menuelevel[1] == main)
        {
            if (command=="help") {
                menueHelp(menuelevel);
            } else if (command=="read") {
                menuelevel[1]=read;
                menueHelp(menuelevel);
            } else if (command=="write") {
                menuelevel[1]=write;
                menueHelp(menuelevel);
            } else if (command=="end") {
                menuelevel[0]=end;
                menueHelp(menuelevel);
            } else {
                Serial.println("\""+command+"\" is not a valid command. Try again or use \"help\".");
            }
        } else {
            menueConfig(menuelevel,command);
        }
        
        break;
    
    default:
        Serial.println("An unknown error ocured.");
        break;
    }
}
void menueHelp(int menuelevel[]) {
    switch (menuelevel[0])
    {
    case main:
    case help:
        Serial.println("Welcome to iRock. Use help in every sub-menue as needed. You can use the following commands: help, config and read.");
        break;
    case config:
        switch (menuelevel[1])
        {
        case read:
            Serial.println("Configuration will be outputtet in JASON format.");
            break;
        case write:
            Serial.println("Put in you new config as JASON without linebreakes.");
            break;
        
        default:
            Serial.println("Configuration: You can use the following commands: help.");
            break;
        }
        break;
    default:
        break;
    }
}
void menueConfig(int menuelevel[], String command) {
    if (menuelevel[0] == config && menuelevel[1] == write) {
        digitalWrite(PA5, HIGH);
        command = "{\"sensor\":\"gps\",\"time\":1351824120,\"data\":[48.756080,2.302038]}";
        StaticJsonDocument<384> doc;
        //int command_len = command.length() + 1;
        //char settings[command_len];
        //command.toCharArray(settings, command_len);
        DeserializationError error = deserializeJson(doc, command);
        if (error) {
            Serial.print(F("deserializeJson() failed: "));
            Serial.println(error.f_str());
            return;
        }
        digitalWrite(PA5, LOW);


    }
}
void menueRead(int menuelevel[], String command) {
    Serial.println("Read Sensor Data: You can use the following commands: help.");
}