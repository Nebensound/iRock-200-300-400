#include "Cli.h"
#include <Signals.h>
#include <ArduinoJson.h>

SimpleCLI cli;

Command cmdHelp;
Command cmdRead;

void errorCallback(cmd_error *errorPtr)
{
    CommandError e(errorPtr);

    Serial.println("ERROR: " + e.toString());

    if (e.hasCommand())
    {
        Serial.println("Did you mean the following?\n" + e.getCommand().toString());
    }
    else
    {
        Serial.println(F("You may use the following commans:"));
        Serial.println(cli.toString());
    }
}

void helpCallback(cmd *cmdPtr)
{
    Serial.println(F("You may use the following commans:"));
    Serial.println(cli.toString());
}

void readCallback(cmd *cmdPtr)
{
    Command cmd(cmdPtr);
    bool error = true;
    for (Signals::SignalId i = Signals::FirstSignal; i < Signals::LastSignal; i = Signals::NextSignal(i))
    {
        if ((String)Signals::Name(i) == cmd.getArg("s/ignal").getValue() || cmd.getArg("s/ignal").getValue() == "all")
        {
            error = false;
            if (cmd.getArg("f/ormat").getValue() == "h")
            {
                Serial.print(Signals::Name(i));
                Serial.print(": ");
                switch (Signals::Type(i))
                {
                case AnalogIntInput:
                case AnalogInput:
                case AnalogDiffInput:
                case AnalogOutput:
                case AnalogRefOutput:
                case MappingVariant:
                case CpuTemp:
                    Serial.print(Signals::GetAnalogValue(i), 3);
                    Serial.println(Signals::Unit(i));
                    break;
                case DigitalInput:
                case DigitalOutput:
                case Switch:
                case Button:
                    switch (Signals::GetDigitalValue(i))
                    {
                    case 0:
                        Serial.println("false");
                        break;
                    case 1:
                        Serial.println("true");
                        break;

                    default:
                        break;
                    }
                    break;

                default:
                    break;
                }
            }
            else if (cmd.getArg("f/ormat").getValue() == "j")
            {
                StaticJsonDocument<96> doc;
                doc["name"] = Signals::Name(i);
                switch (Signals::Type(i))
                {
                case AnalogIntInput:
                case AnalogInput:
                case AnalogDiffInput:
                case AnalogOutput:
                case AnalogRefOutput:
                case MappingVariant:
                case CpuTemp:
                    doc["data"] = Signals::GetAnalogValue(i);
                    doc["unit"] = Signals::Unit(i);
                    break;
                case DigitalInput:
                case DigitalOutput:
                case Switch:
                case Button:
                    doc["data"] = Signals::GetDigitalValue(i);
                    break;

                default:
                    break;
                }
                serializeJson(doc, Serial);
                Serial.println();
            }
        }
    }
    if (error)
    {
        Serial.println("ERROR: \"" + cmd.getArg("s/ignal").getValue() + "\" is not a valid signal!");
    }

    if (cmd.getArg("h/elp").isSet())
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

    cmdHelp = cli.addCommand("help", helpCallback);
    cmdHelp.setDescription("Prints list of all Commands.");

    cmdRead = cli.addCommand("read", readCallback);
    cmdRead.setDescription("Command to read from a signal.");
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
        Serial.println("##: " + input);
        cli.parse(input);
    }
}
