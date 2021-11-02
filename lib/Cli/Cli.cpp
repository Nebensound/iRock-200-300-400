#include "Cli.h"
#include <Signals.h>
#include <ArduinoJson.h>

SimpleCLI cli;

Command cmdHelp;
Command cmdRead;
Command cmdWrite;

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
            if (!cmd.getArg("j/son").isSet())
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
                        Serial.print("false");
                        break;
                    case 1:
                        Serial.print("true");
                        break;

                    default:
                        break;
                    }
                    break;

                default:
                    break;
                }
            }
            else if (cmd.getArg("j/son").isSet())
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
}

void writeCallback(cmd *cmdPtr)
{
    Command cmd(cmdPtr);
    bool error = true;
    for (Signals::SignalId i = Signals::FirstSignal; i < Signals::LastSignal; i = Signals::NextSignal(i))
    {
        if ((String)Signals::Name(i) == cmd.getArg("s/ignal").getValue())
        {
            error = false;
            if (!cmd.getArg("j/son").isSet())
            {
                switch (Signals::Type(i))
                {
                case AnalogIntInput:
                case AnalogInput:
                case AnalogDiffInput:
                case AnalogOutput:
                case AnalogRefOutput:
                case MappingVariant:
                case CpuTemp:
                    Signals::SetAnalogValue(i, cmd.getArg("v/alue").getValue().toFloat());
                    Serial.println((String)Signals::Name(i) + " set to " + cmd.getArg("v/alue").getValue().toFloat());
                    break;
                case DigitalInput:
                case DigitalOutput:
                case Switch:
                case Button:
                    bool value;
                    if (cmd.getArg("v/alue").getValue() == "false" || cmd.getArg("v/alue").getValue() == "0")
                    {
                        value = false;
                    }
                    else if (cmd.getArg("v/alue").getValue() == "true" || cmd.getArg("v/alue").getValue() == "1")
                    {
                        value = true;
                    }
                    Signals::SetDigitalValue(i, value);
                    Serial.print((String)Signals::Name(i) + " set to ");
                    if (value)
                    {
                        Serial.println("true");
                    }
                    if (!value)
                    {
                        Serial.println("false");
                    }

                    break;

                default:
                    break;
                }
            }
            else if (cmd.getArg("j/son").isSet())
            {
                Serial.println("setting variables is not possible with this ");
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
    cmdRead.addFlagArgument("j/son");
    cmdRead.addFlagArgument("h/elp");

    cmdRead = cli.addCommand("write", writeCallback);
    cmdRead.setDescription("Command to write to a signal.");
    cmdRead.addPositionalArgument("s/ignal");
    cmdRead.addPositionalArgument("v/alue");
    cmdRead.addFlagArgument("j/son");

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
