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
};
extern struct Calibration cals[];

// All Analog Inputs
struct Analogin
{
    unsigned int pin;
    int gain;
    String name;
    int scale;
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
    unsigned int com;
    unsigned int min;
    unsigned int max;
    String print(int value, String name = "")
    {
        // Construct integer
        String valueassting = String(value);
        String factor = String(powint(10, DIGETS));
        String number;
        if (valueassting.length() < DIGETS)
        {
            number = "0." + factor.substring(valueassting.length()+1) + valueassting;
        }
        else
        {
            number = String(value / powint(10, DIGETS)) + "." + valueassting.substring(valueassting.length() - DIGETS);
        }

        // Add Name
        if (name != "")
        {
            return String(name + ": " + number);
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
    bool com;
    bool last;
    String print(bool value, String name = "")
    {
        if (name != "")
        {
            return String(name + ": " + value);
        }
        else
        {
            return String(value);
        }
    };
};
extern struct DigitalValue digitalvalues[];

#endif // SETUPHARDWARE_H