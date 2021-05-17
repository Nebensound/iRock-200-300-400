#include "serial.h"

// Human readable Argumentes for menuelevels.
enum menuelevelnames{main = 0, help = 1, config, read, end, write};

// Human readabel Arguments for every signal
//enum signals{DB07, GPO_3, GPO_4, DB01, DB02, MP_Load_sw_U, MP_Load_U, MP_Batt_U, MP_Charge, AD_Shunt, MP_C1, MP_C2, MP_C3, MP_C4, AD_Load, AD_Load_sw, AD_Charge, AD_VirtualGnd, DB03,Vrev3V, DB04, DB05, BU_4, LED5, LED4, LED3, LED2, LED1, Temp, GPO_5, GPO_6, GPI_1, GPI_2, GPI_3, GPI_4, USB_N, USB_P, SWDIO, SWCLK, DB06, GPO_Load_sw, GPO_1, GPO_2, DB08, GPO_Charge, GPO_Load , MR_On, MR_Off, BU_C1, BU_C2, BU_C3};

// Stores the menue you are in. menuelevelnames translates the number to human readabel argumentes.
int menuelevel[3] = {main,main};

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
                menuelevel[1]=end;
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
        DynamicJsonDocument doc(1000);
        int command_len = command.length() + 1;
        char settings[command_len];
        command.toCharArray(settings, command_len);
        DeserializationError error = deserializeJson(doc, settings);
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