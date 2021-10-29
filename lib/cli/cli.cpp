#include "Cli.h"
#include <Signals.h>

SimpleCLI cli;

Command cmdRead;

void errorCallback(cmd_error *errorPtr)
{
    CommandError e(errorPtr);

    Serial.println("ERROR: " + e.toString());

    if (e.hasCommand())
    {
        Serial.println("Did you mean? " + e.getCommand().toString());
    }
    else
    {
        Serial.println(cli.toString());
    }
}

void readCallback(cmd *cmdPtr)
{
    Command cmd(cmdPtr);
    if (cmd.getArg("help").isSet())
    {
        Serial.println("HELP!!!");
    }

    /* Argument argN = cmd.getArgument("num");
    String argVal = argN.getValue();
    int n = argVal.toInt();

    Argument argStr = cmd.getArgument("str");
    String strVal = argStr.getValue();

    Argument argC = cmd.getArgument("c");
    bool c = argC.isSet();

    if (c)
        strVal.toUpperCase();

    for (int i = 0; i < n; i++)
    {
        Serial.println(strVal);
    } */
}

void pongCallback(cmd *cmdPtr)
{
    Command cmd(cmdPtr);

    int argNum = cmd.countArgs();

    for (int i = 0; i < argNum; i++)
    {
        Serial.println(cmd.getArgument(i).getValue());
    }
}

void Cli::setup(unsigned int speed, bool initial_wait)
{
    Serial.begin(speed);
    while (!Serial)
        ;
    if (initial_wait)
        delay(2000);
    cmdRead = cli.addCommand("read", readCallback);
    cmdRead.addPositionalArgument("s/ignal", "all");
    cmdRead.addArgument("f/ormat", "h");
    cmdRead.addFlagArgument("h/elp");

    cli.setOnError(errorCallback);
}

void serialEvent()
{
    if (Serial.available())
    {
        String input = Serial.readStringUntil('\n');
        Serial.println("##" + input);
        cli.parse(input);
    }
}
