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
    if (thiscommand == "hardware")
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
        Serial.println("Choose from the following Hardware-Setups:\n- nucleo\n- Hardware1_0_0");
    }
    else if (thiscommand == "nucleo")
    {
        hardware = nucleo;
        setuphardware();
        Serial.println("Hardware changed!");
    }
    else if (thiscommand == "Hardware1_0_0")
    {
        hardware = Hardware1_0_0;
        setuphardware();
        Serial.println("Hardware changed!");
    }
    else
    {
        cmderror(command);
    }
}