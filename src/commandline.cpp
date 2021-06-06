#include "commandline.h"
#include "Arduino.h"
#include "commandline/read.h"
#include "commandline/configure.h"
#define ENABLE_HWSERIAL1

void commadline()
{
    String command; // incoming serial data

    if (Serial.available() > 0)
    {
        // set command to incoming stream devided by "newline"
        command = Serial.readStringUntil('\n');
        // Divide command by location of the first " "
        String thiscommand = command.substring(0, command.indexOf(' '));
        String newcommand = command.substring(command.indexOf(' ') + 1, command.length());
        // Human readabel Arguments for commands
        // enum command{read, help};
        // Translate Sting into int of the commad
        if (thiscommand == "help")
        {
            Serial.println("Welcome to iRock.\nYou may use help after every command to get help for this spesivic command. You may use the following commands: help, read or config");
        }
        else if (thiscommand == "read")
        {
            cmdread(newcommand);
        }
        else if (thiscommand == "conf" || thiscommand == "config")
        {
            cmdconfigure(newcommand);
        }
        else
        {
            cmderror(command);
        }
    }
}
void cmderror(String command, String type)
{
    Serial.println(type + " \"" + command + "\" could not be found or needs additional commands to work. Consider typing \"help\" to get help.");
}
