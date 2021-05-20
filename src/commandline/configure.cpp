#include "commandline.h"
#include "commandline/configure.h"
#include "IO.h"
#include "Arduino.h"
#include "pinout.h"

void cmdconfigure(String command)
{
    // Divide command by location of the first " "
    String thiscommand = command.substring(0, command.indexOf(' '));
    String newcommand = command.substring(command.indexOf(' ') + 1, command.length());
    if (thiscommand == "hardware" || thiscommand == "hard")
    {
        cmdconfigurehardware(newcommand);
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
        setuphardware();
        Serial.println("Hardware set to nucleo!");
    }
    else if (thiscommand == "V1")
    {
        hardware = V1;
        setuphardware();
        Serial.println("Hardware set to V1!");
    }
    else
    {
        cmderror(command, "Hardware");
    }
}