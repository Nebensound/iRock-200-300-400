#include "commandline/read.h"
#include "Arduino.h"
#include "pinout.h"
#include "commandline.h"
#include "IO.h"

void cmdread(String command)
{
    // Divide command by location of the first " "
    String thiscommand = command.substring(0, command.indexOf(' '));
    String newcommand = command.substring(command.indexOf(' ') + 1, command.length());

    // check for names of pins
    byte ispin = none;
    byte israwpin = none;
    for (byte i = 0; i < maxpins; i++)
    {
        if (pins[i].name == thiscommand)
        {
            ispin = i;
            break;
        }
        if (pins[i].name == newcommand)
        {
            israwpin = i;
            break;
        }
    }
    // print init
    if (thiscommand == "init")
    {
        for (byte i = 0; i < maxpins; i++)
        {
            if (pins[i].type != none)
            {
                Serial.println(pins[i].name + ":" + pins[i].type + ";" + pins[i].pin + ";" + pins[i].gain);
            }
        }
    }
    // print hardware
    else if (thiscommand == "hardware" || thiscommand == "hard"){
        Serial.println(hardware);
    }
    // print RAW values
    else if (thiscommand == "raw")
    {
        if (newcommand == "all")
        {
            for (byte i = 0; i < maxpins; i++)
            {
                readvalue(i, true);
            }
        }
        else if (israwpin != none)
        {
            readvalue(ispin);
        }
        else
        {
            cmderror(thiscommand);
        }
    }
    // print all values
    else if (thiscommand == "all")
    {
        for (byte i = 0; i < maxpins; i++)
        {
            readvalue(i);
        }
    }
    // print spesivic value
    else if (ispin != none)
    {
        readvalue(ispin);
    }
    else
    {
        cmderror(thiscommand);
    }
}

void readvalue(byte pin, bool raw)
{
    if (pins[pin].type == none)
    {
        return;
    }
    else if (raw)
    {
        Serial.println(pins[pin].name + "_raw:" + values[pin].raw);
    }
    else if (pins[pin].type == AD_In)
    {
        readvalueAnalog(pin);
    }
    else if (pins[pin].type == Input || pins[pin].type == Output)
    {
        readvalueDigital(pin);
    }
}

void readvalueAnalog(byte pin)
{

    String format = "%i.%0" + String(DIGETS) + "i\n";
    Serial.print(pins[pin].name + ":");
    Serial.printf(format.c_str(), values[pin].com / powint(10, DIGETS), values[pin].com % powint(10, DIGETS));
}

void readvalueDigital(byte pin)
{

    Serial.print(pins[pin].name + ":");
    if (values[pin].com == 1)
    {
        Serial.println("on");
    }
    else
    {
        Serial.println("off");
    }
}