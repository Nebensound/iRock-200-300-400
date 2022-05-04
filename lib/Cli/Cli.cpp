#include "Cli.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <Signals.h>
#include <Pins.h>

SimpleCLI Cli::cli;

Command Cli::cmdHelp;
Command Cli::cmdRead;
Command Cli::cmdWrite;
Command Cli::cmdConfig;
Command Cli::cmdInfo;

bool Cli::printErrors;
bool Cli::printWarnings;
bool Cli::printInfos;

String CommandSymbole = "##: ";

static float ToFloat(String Val)
{
  bool ValNeg = false;
  long ValInt = 0;
  long ValDec = 0;
  int ValDecs = 0;

  if (Val[0] == '+')
  {
    ValNeg = false;
    Val.remove(0, 1);
  }
  else if (Val[0] == '-')
  {
    ValNeg = true;
    Val.remove(0, 1);
  }
  int DP = Val.indexOf(".");
  if (DP < 0)
  {
    ValInt = atol(Val.c_str());
    ValDec = 0;
    ValDecs = 0;
  }
  else
  {
    if (DP > 6)
    {
      return 0.0;
    }
    ValInt = atol(Val.c_str());
    Val.remove(0, DP + 1);
    ValDec = atol(Val.c_str());
    ValDecs = Val.length();
  }
  if (ValDecs > 6)
  {
    return 0.0;
  }
  const float Pow10[]{1.0, 10.0, 100.0, 1000.0, 10000.0, 100000.0, 1000000.0};
  if (ValNeg)
  {
    return -(((float)ValInt) + (((float)ValDec) / Pow10[ValDecs]));
  }
  return ((float)ValInt) + (((float)ValDec) / Pow10[ValDecs]);
}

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
    Serial.println(Cli::cli.toString());
  }
}

void helpCallback(cmd *cmdPtr)
{
  Serial.println(F("You may use the following commans:"));
  Serial.println(Cli::cli.toString());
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
        case I2CTemp:
          Serial.print(Signals::GetAnalogValue(i), 3);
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
        case I2CTemp:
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
  for (Pins::PinId i = Pins::FirstPin; i < Pins::LastPin; i = Pins::NextPin(i))
  {
    if ((String)Pins::Name(i) == cmd.getArg("p/in").getValue() || (cmd.getArg("s/ignal").getValue() == "pin" && ((String)Pins::Name(i) == cmd.getArg("p/in").getValue() || cmd.getArg("p/in").getValue() == "all")))
    {
      error = false;
      if (!cmd.getArg("j/son").isSet())
      {
        Serial.print(Pins::Name(i));
        Serial.print(": ");
        switch (Pins::Type(i))
        {
        case AnalogInputPin:
        case AnalogOutputPin:
          Serial.print(Pins::ReadAnalog(i), 3);
          Serial.println("V");
          break;
        case I2CTempPin:
          Serial.print(Pins::ReadAnalog(i), 1);
          Serial.println("C");
          break;
        case DigitalInputPin:
        case DigitalInputPullUpPin:
        case DigitalInputPullDownPin:
        case DigitalOutputPin:
        case DigitalOutputOpenDrainPin:
          if (Pins::ReadDigital(i))
          {
            Serial.println("true");
          }
          if (!Pins::ReadDigital(i))
          {
            Serial.println("false");
          }
          break;
        case NotAPin:
          Serial.println("Error: Not a Pin!");

        default:
          break;
        }
      }
      else if (cmd.getArg("j/son").isSet())
      {
        StaticJsonDocument<96> doc;
        doc["name"] = Pins::Name(i);
        switch (Pins::Type(i))
        {
        case AnalogInputPin:
        case AnalogOutputPin:
          doc["data"] = Pins::ReadAnalog(i);
          doc["unit"] = "V";
          break;
        case I2CTempPin:
          doc["data"] = Pins::ReadAnalog(i);
          doc["unit"] = "C";
          break;
        case DigitalInputPin:
        case DigitalInputPullUpPin:
        case DigitalInputPullDownPin:
        case DigitalOutputPin:
        case DigitalOutputOpenDrainPin:
          doc["data"] = Pins::ReadDigital(i);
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
          const float Val = ToFloat(cmd.getArg("v/alue").getValue());
          Signals::SetAnalogValue(i, Val);
          Serial.println((String)Signals::Name(i) + " set to " + Val);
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

void configCallback(cmd *cmdPtr)
{
  Serial.println(F("CONFIG"));
}

void infoCallback(cmd *cmdPtr)
{
  Command cmd(cmdPtr);
  bool error = true;
  if ((String)cmd.getArg("command").getValue() == "list")
  {
    if (cmd.getArg("s/ignal").getValue() != "none")
    {
      Serial.println("*** Signals ***");
      for (Signals::SignalId i = Signals::FirstSignal; i < Signals::LastSignal; i = Signals::NextSignal(i))
      {
        if (cmd.getArg("s/ignal").getValue() == (String)Signals::Name(i) || cmd.getArg("s/ignal").getValue() == "all")
        {
          error = false;
          if (!cmd.getArg("j/son").isSet())
          {
            Serial.println(Signals::Name(i));
          }
          else if (cmd.getArg("j/son").isSet())
          {
            StaticJsonDocument<96> doc;
            doc["name"] = Signals::Name(i);
            serializeJson(doc, Serial);
            Serial.println();
          }
        }
      }
    }
    if (cmd.getArg("p/in").getValue() != "none")
    {
      Serial.println("*** Pins ***");
      for (Pins::PinId i = Pins::FirstPin; i < Pins::LastPin; i = Pins::NextPin(i))
      {
        if (cmd.getArg("p/in").getValue() == (String)Pins::Name(i) || cmd.getArg("p/in").getValue() == (String) "all")
        {
          error = false;
          if (!cmd.getArg("j/son").isSet())
          {
            Serial.println(Pins::Name(i));
          }
          else if (cmd.getArg("j/son").isSet())
          {
            StaticJsonDocument<96> doc;
            doc["name"] = Pins::Name(i);
            serializeJson(doc, Serial);
            Serial.println();
          }
        }
      }
    }
  }
  if (error)
  {
    Serial.println("ERROR: \"" + cmd.getArg("s/ignal").getValue() + "\" is not a valid signal!");
  }

  if (cmd.getArg("command").getValue() == "help" || cmd.getArg("h/elp").isSet())
  {
    Serial.println("HELP!!!");
  }
}

void Cli::setup(unsigned int speed, bool initial_wait, bool errors, bool warnings, bool infos)
{

  printErrors = errors;
  printWarnings = warnings;
  printInfos = infos;

  Serial.begin(speed);
  while (!Serial)
    ;
  if (initial_wait)
    delay(2000);

  cmdHelp = Cli::cli.addCommand("help", helpCallback);
  cmdHelp.setDescription("Prints list of all Commands.");

  cmdRead = Cli::cli.addCommand("read", readCallback);
  cmdRead.setDescription("Command to read from a signal or pin.");
  cmdRead.addPositionalArgument("s/ignal", "all");
  cmdRead.addPositionalArgument("p/in", "all");
  cmdRead.addFlagArgument("j/son");
  cmdRead.addFlagArgument("h/elp");

  cmdWrite = Cli::cli.addCommand("write", writeCallback);
  cmdWrite.setDescription("Command to write to a signal.");
  cmdWrite.addPositionalArgument("s/ignal");
  cmdWrite.addPositionalArgument("v/alue");
  cmdWrite.addFlagArgument("j/son");

  cmdConfig = Cli::cli.addCommand("config", configCallback);
  cmdConfig.setDescription("Command to configure iRock.");

  cmdInfo = Cli::cli.addCommand("info", infoCallback);
  cmdInfo.setDescription("Command to get informations on pins, signals and more.");
  cmdInfo.addPositionalArgument("command", "help");
  cmdInfo.addArgument("p/in", "none");
  cmdInfo.addArgument("s/ignal", "none");
  cmdInfo.addFlagArgument("j/son");
  cmdInfo.addFlagArgument("h/elp");

  Cli::cli.setOnError(errorCallback);
}

void Cli::start(String greetings)
{
  if (greetings != "")
    Serial.println(greetings);
  Serial.print(CommandSymbole);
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
      Cli::cli.parse(Cmd);
      Cmd = "";
      Serial.print(CommandSymbole);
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

void Cli::print(String meassage)
{
  String print = "\n" + meassage + "\n" + CommandSymbole;
  Serial.print(print);
};

void Cli::printJson(String meassage)
{
  String print = "\n" + meassage + "\n" + CommandSymbole;
  Serial.print(print);
};

void Cli::printError(String meassage)
{
  if (printErrors && meassage != "")
  {
    String print = "ERROR: " + meassage;
    Cli::print(print);
  }
};

void Cli::printWarning(String meassage)
{
  if (printWarnings && meassage != "")
  {
    String print = "WARN: " + meassage;
    Cli::print(print);
  }
};

void Cli::printInfo(String meassage)
{
  if (printInfos && meassage != "")
  {
    String print = "INFO: " + meassage;
    Cli::print(print);
  };
}