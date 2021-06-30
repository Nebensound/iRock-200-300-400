#ifndef SETUPHARDWARE_H
#define SETUPHARDWARE_H
#include <Arduino.h>
#include "main.h"
#ifndef DIGETS
#define DIGETS 3
#endif // DIGETS

#ifndef ANALOGRESULUTION
#define ANALOGRESULUTION 12
#endif // ANALOGRESULUTION

// Array to store calibrations of pin
struct Calibration
{
    int offset;
    unsigned int factor;
    int calibrate(int value)
    {
        return value * factor + offset;
    }
};
extern struct Calibration cals[];

// Struct for Scale
struct Scale
{
    int lowref, lowist, highref, highist;
    int gradient()
    {
        return (highist - lowist) / (highref - lowref);
    };
    int intercept0()
    {
        return lowist - gradient() * lowref;
    };
    int calcscale(int value) { return gradient() * value + intercept0(); }
};

// All Analog Inputs
struct Analogin
{
    unsigned int pin;
    int gain;
    String name;
    String unit;
    Scale scale;
};
extern struct Analogin analoginputs[];

// All Digital Inputs
struct Digitalin
{
    unsigned int pin;
    String name;
    bool button;
    byte type;
};
extern struct Digitalin digitalinputs[];

// All Outputs
struct Output
{
    unsigned int pin;
    String name;
    byte reset;
    byte type;
};
extern struct Output outputs[];

// Number of Analog Inputs
extern const byte numberofanaloginputs;

// Number of Digital Inputs
extern const byte numberofdigitalinputs;

// Number of All Inputs
extern const byte numberofinputs;

// Number of Outputs
extern const byte numberofoutputs;

// Detailed Error Struct
struct Error
{
    bool loadswU, loadU, batU, chargeU, shunt, C1, C2, C3, C4, load, loadsw, charge, all_last;
    bool all()
    {
        return (loadswU || loadU || batU || chargeU || shunt || C1 || C2 || C3 || C4 || load || loadsw || charge);
    };
};
extern struct Error finalshutoff;
extern struct Error chargedisconnect;
extern struct Error loaddisconnect;
extern struct Error loadswdisconnect;

// Limits to test for error
struct Limits
{
    int highOff;
    int highRecover;
    int lowOff;
    int lowRecover;
};

// Systhem Error
extern byte error;
enum ErrorCodes
{
    none,
    HighLoad,
    BatUnderVoltage,
    BatOverVoltage
};

// Systhem Status
extern byte status;
enum Status
{
    Bootup,
    Normal,
    FinalShutOff,
    Error
};

// initialization function
void setuphardware();
void calsinit();
void resetminmax();
int powint(int base, int exponent);
enum Rangetype
{
    upper,
    lower,
    both
};
bool range(byte i, struct Limits limits, bool ist, byte type = both);

// Struct to store analog values
struct AnalogValue
{
    unsigned int raw;
    unsigned int com(byte id)
    {
        int value;

        // Calcutate fiste value
        value = (raw * powint(10, DIGETS) * 33 / 10) / (powint(2, ANALOGRESULUTION) - 1);

        // Apply Gain
        if (analoginputs[id].gain > 0)
        {
            value = value * analoginputs[id].gain;
        }
        else if (analoginputs[id].gain < 0)
        {
            value = value / (-1 * analoginputs[id].gain);
        }

        // Apply Scale
        value = analoginputs[id].scale.calcscale(raw);

        // Apply calibration
        value = cals[id].calibrate(value);

        // Return final int
        return value;
    };
    unsigned int min;
    unsigned int max;
    String print(byte id, bool name)
    {
        // Construct integer
        String valueassting = String(com(id));
        String factor = String(powint(10, DIGETS));
        String number;
        if (valueassting.length() < DIGETS)
        {
            number = "0." + factor.substring(valueassting.length() + 1) + valueassting;
        }
        else
        {
            number = String(com(id) / powint(10, DIGETS)) + "." + valueassting.substring(valueassting.length() - DIGETS);
        }

        // Add unit
        number = String(number + analoginputs[id].unit);

        // Add Name and return
        if (name)
        {
            return String(analoginputs[id].name + ": " + number);
        }
        else
        {
            return String(number);
        }
    };
};
extern struct AnalogValue analogvalues[];

// Array for digital Values
struct DigitalValue
{
    uint32_t raw;
    bool com()
    {
        bool pinstate;
        switch (raw)
        {
        case LOW:
            pinstate = false;
            break;
        case HIGH:
            pinstate = true;
            break;
        default:
            break;
        }
        return pinstate;
    };
    bool last;
    String print(byte id, bool name)
    {
        String value;
        if (com())
        {
            value = "true";
        }
        else
        {
            value = "false";
        }
        if (name)
        {
            return String(digitalinputs[id].name + ": " + value);
        }
        else
        {
            return String(value);
        }
    };
};
extern struct DigitalValue digitalvalues[];

// Stores the most reasoned command
extern String command;

#endif // SETUPHARDWARE_H