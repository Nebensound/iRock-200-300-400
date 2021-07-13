#include "commandline.h"
#include "Arduino.h"
#include "TaskManagerIO.h"
#include <climits>
#include "setup.h"
#include <ExecWithParameter.h>

void setupcommandline()
{
    /* if (Serial.available() >0)
        {
            command=Serial.readStringUntil('\n');
            auto task = new ExecWithParameter<String>(commandline, command);
            taskManager.execute(task);
            command = "";
        } */
}

void commandline(String newcommand)
{/* 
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
        Serial.println(F("iRock help\nYou may use help after every command to get help for this specific command. On top level you may use the following commands: \n- help\n- read\n- config"));
    }
    else if (commands[0] == "help")
    {
    } */
}