#include "commandline.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include <climits>
#include "setup.h"

void setupcommandline()
{
    while (Serial.available())
    {
        char letter = Serial.read();
        Serial.print(letter);
        if (letter == '\n')
        {
            taskManager.execute(commandline);
        }
        else if (letter == char(8))
        {
            command = command.substring(0, command.length() - 1);
        }
        else
        {
            command = command + String(letter);
        }
    }
}

void commandline()
{
    // Clean String
    String newcommand;
    newcommand = command;
    command = "";
    newcommand.trim();
    newcommand.toLowerCase();
    while (newcommand.indexOf("  ") != -1)
    {
        newcommand.replace("  ", " ");
    }
    // Count number of Comands
    byte numberofcommands = 1;
    String countcommand = newcommand;
    while (countcommand.indexOf(" ") != -1)
    {
        countcommand = countcommand.substring(countcommand.indexOf(" ") + 1);
        numberofcommands++;
    }
    // Write Array with commands
    String commands[numberofcommands];
    for (byte i = 0; i < numberofcommands; i++)
    {
        commands[i] = newcommand.substring(0, newcommand.indexOf(" "));
        newcommand = newcommand.substring(newcommand.indexOf(" ") + 1, newcommand.length());
    }
    if (commands[0] == "help")
    {
        Serial.println("iRock help\nYou may use help after every command to get help for this specific command. On top level you may use the following commands: \n- help\n- read\n- config");
    } else if (commands[0] == "help")
    {
        /* code */
    }
    
}