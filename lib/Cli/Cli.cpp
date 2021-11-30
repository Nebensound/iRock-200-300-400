#include "Cli.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <Utility.h>
#include <Signals.h>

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
          Serial.print(Utility::FormatSQ15x16(Signals::GetAnalogValue(i), 3));
          Serial.println(Signals::Unit(i));
          break;
        case DigitalInput:
        case DigitalOutput:
        case DigitalRelay:
        case Switch:
        case Button:
          if (Signals::GetDigitalValue(i))
          {
            Serial.println("true");
          }
          if (!Signals::GetDigitalValue(i))
          {
            Serial.println("false");
          }
          break;
        case NotASignal:
          Serial.println("Error: Not a Signal!");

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
        case DigitalRelay:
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
        {
          const SQ15x16 Val = Utility::ToSQ15x16(cmd.getArg("v/alue").getValue());
          Signals::SetAnalogValue(i, Val);
          Serial.println((String)Signals::Name(i) + " set to " + Utility::FormatSQ15x16(Val, 0));
          error = false;
          break;
        }
        case DigitalInput:
        case DigitalOutput:
        case DigitalRelay:
        case Switch:
        case Button:
        {
          bool value = false;
          const String Val = cmd.getArg("v/alue").getValue();
          if ((Val == "true") || (Val == "1"))
          {
            value = true;
          }
          Signals::SetDigitalValue(i, value);
          Serial.println((String)Signals::Name(i) + " set to " + (value ? "true" : "false"));
          error = false;
          break;
        }
        default:
          break;
        }
      }
      else if (cmd.getArg("j/son").isSet())
      {
        Serial.println("setting variables is not possible with this Software Version");
        error = false;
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

  cmdWrite = cli.addCommand("write", writeCallback);
  cmdWrite.setDescription("Command to write to a signal.");
  cmdWrite.addPositionalArgument("s/ignal");
  cmdWrite.addPositionalArgument("v/alue");
  cmdWrite.addFlagArgument("j/son");

  cli.setOnError(errorCallback);
  Serial.print("Cmd: ");
}

static String Cmd = "";

void serialEvent()
{
  while (Serial.available())
  {
    int Key = Serial.read();
    switch (Key)
    {
    case '\n':
      Serial.println();
      cli.parse(Cmd);
      Cmd = "";
      Serial.print("Cmd: ");
      break;
    case '\b':
      if (Cmd.length() > 0)
      {
        Serial.print("\b \b");
        Cmd.remove(Cmd.length() - 1);
      }
      break;
    default:
      if (Key > 0)
      {
        Cmd.concat((char)Key);
        Serial.print((char)Key);
      }
      break;
    }
  }
}
