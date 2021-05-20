#include "commandline/read.h"
#include "Arduino.h"
#include "pinout.h"
#include "commandline.h"

void cmdread(String command)
{
    // Divide command by location of the first " "
    String thiscommand = command.substring(0, command.indexOf(' '));
    String newcommand = command.substring(command.indexOf(' ') + 1, command.length());

    // check for names of pins
    int ispin = none;
    int israwpin = none;
    for (int i = 0; i < maxpins; i++)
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
        for (int i = 0; i < maxpins; i++)
        {
            if (pins[i].type != none)
            {
                Serial.println(pins[i].name + ":" + pins[i].type + ";" + pins[i].pin + ";" + pins[i].gain);
            }
        }
    }
    // print RAW values
    else if (thiscommand == "raw")
    {
        if (newcommand == "all")
        {
            for (int i = 0; i < maxpins; i++)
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
        for (int i = 0; i < maxpins; i++)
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

void readvalue(int pin, bool raw)
{
    if (pins[pin].type == none)
    {
        return;
    }
    else if (raw)
    {
        Serial.println(pins[pin].name + "_raw:" + pins[pin].rawvalue);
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

void readvalueAnalog(int pin)
{

    String format = "%i.%0" + String(DIGETS) + "i\n";
    Serial.print(pins[pin].name + ":");
    Serial.printf(format.c_str(), pins[pin].value / powint(10, DIGETS), pins[pin].value % powint(10, DIGETS));
}

void readvalueDigital(int pin)
{

    Serial.print(pins[pin].name + ":");
    if (pins[pin].value == 1)
    {
        Serial.println("on");
    }
    else
    {
        Serial.println("off");
    }
}