#include "commandline.h"
#include "commandline/configure.h"
#include "IO.h"
#include "Arduino.h"
#include "pinout.h"
#include <EEPROM.h>

void cmdconfigure(String command)
{
    // Divide command by location of the first " "
    String thiscommand = command.substring(0, command.indexOf(' '));
    String newcommand = command.substring(command.indexOf(' ') + 1, command.length());
    if (thiscommand == "hardware" || thiscommand == "hard")
    {
        cmdconfigurehardware(newcommand);
    }
    else if (thiscommand == "calibration" || thiscommand == "cal")
    {
        cmdconfigurecalibration(newcommand);
    }
    else
    {
        cmderror(command);
    }
}

void cmdconfigurehardware(String command)
{
    // Divide command by location of the first " "
    String thiscommand = command.substring(0, command.indexOf(' '));
    String newcommand = command.substring(command.indexOf(' ') + 1, command.length());
    if (thiscommand == "help")
    {
        Serial.println("Choose from the following Hardware-Setups:\n- nucleo\n- V1");
    }
    else if (thiscommand == "nucleo")
    {
        hardware = nucleo;
        EEPROM.write(0, hardware);
        setuphardware();
        Serial.println("Hardware set to nucleo!");
    }
    else if (thiscommand == "V1")
    {
        hardware = V1;
        EEPROM.write(0, hardware);
        setuphardware();
        Serial.println("Hardware set to V1!");
    }
    else
    {
        cmderror(command, "Hardware");
    }
}

void cmdconfigurecalibration(String command)
{
    // Divide command by location of the first " "
    String thiscommand = command.substring(0, command.indexOf(' '));
    String newcommand = command.substring(command.indexOf(' ') + 1, command.length());
    if (thiscommand == "factor")
    {
        cmdconfigurecalibrationwrite(newcommand, factor);
    }
    else if (thiscommand == "offset")
    {
        cmdconfigurecalibrationwrite(newcommand, offset);
    }

    else
    {
        cmderror(newcommand);
    }
}
void cmdconfigurecalibrationwrite(String command, byte type)
{
    // Divide command by location of the first " "
    String thiscommand = command.substring(0, command.indexOf(' '));
    String newcommand = command.substring(command.indexOf(' ') + 1, command.length());
    // check for names of pins
    byte ispin = none;
    for (byte i = 0; i < maxpins; i++)
    {
        if (pins[i].name == thiscommand)
        {
            ispin = i;
            break;
        }
    }
    if (ispin == none)
    {
        cmderror(thiscommand, "Pin");
    }
    else
    {
        float input = newcommand.toFloat() * powint(10, DIGETS);
        String format = "%i.%0" + String(DIGETS) + "i\n";
        switch (type)
        {
        case factor:
            cals[ispin].factor = round(input);
            Serial.print(pins[ispin].name + ".factor:");
            Serial.printf(format.c_str(), cals[ispin].factor / powint(10, DIGETS), cals[ispin].factor % powint(10, DIGETS));
            break;
        case offset:
            cals[ispin].offset = round(input);
            Serial.print(pins[ispin].name + ".offset:");
            Serial.printf(format.c_str(), cals[ispin].offset / powint(10, DIGETS), cals[ispin].offset % powint(10, DIGETS));
            break;

        default:
            break;
        }
    }
}