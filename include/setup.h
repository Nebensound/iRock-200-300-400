#ifndef SETUPHARDWARE_H
#define SETUPHARDWARE_H
#include <Arduino.h>
#include "main.h"
#include <climits>
#ifndef DIGETS
#define DIGETS 3
#endif // DIGETS

#ifndef ANALOGRESULUTION
#define ANALOGRESULUTION 12
#endif // ANALOGRESULUTION

// struct that stores the nessesary values for the calibration via comandline
struct Calibration
{
    int offset;               // offset added to the final value in the unit the input is in
    unsigned int factor;      // factor the final value is multiblyed with
    int eeAddress;            // Adress in eeprom were the calibation is stored (first offset than fector)
    int calibrate(int value); // method to apply calipration th given value
};

// struct to store the nessesary values to apply the scale to the input
struct Scale
{
    int lowref = 0,           // x value of the lower point given
        lowist = 0,           // y value of the lower point given
        highref = 1,          // x value of the upper point given
        highist = 1;          // y value of the upper point given
    int gradient();           // the calculated gradient for the given points
    int offset();             // the calculated offset for the given points
    int calcscale(int value); // method to apply scale to given value
};

// human readabel types to set the limits
enum Rangetype : byte
{
    none,  // no limit trigger error
    upper, // only an upper limit is set. lower limit is ignored
    lower, // only an lower limit is set. upper limit is ignored
    both   // both limits trigger
};

// stuct that contains the limits the input needs to stay in to cause no error
struct Limits
{
    int highOff;                                                                         // the upper value the error is triggered
    int highRecover;                                                                     // the upper value the error will recover
    int lowOff;                                                                          // the lower value the error will trigger
    int lowRecover;                                                                      // the lower value the error will recover
    byte type;                                                                           // sets the type of the limit pased on enum Rangetype
    void setnolimit();                                                                   // erase limit
    void setupperlimit(int newhighOff, int newhighRecover);                              // set upper limit only
    void setlowerlimit(int newlowOff, int newlowRecover);                                // set lower limit only
    void setlimit(int newhighOff, int newhighRecover, int newlowOff, int newlowRecover); // set limit
};

// human readabel errorcodes used in the Status
enum ErrorCodes : byte
{
    noerror,   // no errors have occured yet everything is ok
    ValueHigh, // vallue was reportetd to high
    ValueLOW,  // vallue was reportetd to low
};

//struct that stores all errors for a given input.
struct Status
{
    struct Limits limit;      // the limits that cause the status to change
    byte errorcode = noerror; // the errorcode pased on enum ErrorCodes of the last known true state
    bool status(int value);   // error status: false says everything is all right
    bool laststatus;          // last error status: false says everything was all right
};

//struct that stores all errors for all inputs.
struct StatusLight
{
    byte errorcode[2] = {noerror}; // the errorcode pased on enum ErrorCodes of the last known true state
    bool status;                   // error status: false says everything is all right
    bool laststatus;               // last error status: false says everything was all right
};
extern struct StatusLight Errors[4];
/* for (byte i = 0; i < AnalogInputNumbersEnd; i++)
    {
        if (analoginputs[i].finalshutoff.status(analoginputs[i].calvalue()))
        {
            finalshutoff=true;
        }
        if (analoginputs[i].chargedisconnect.status(analoginputs[i].calvalue()))
        {
            chargedisconnect=true;
        }
        if (analoginputs[i].loaddisconnect.status(analoginputs[i].calvalue()))
        {
            loaddisconnect=true;
        }
        if (analoginputs[i].loadswdisconnect.status(analoginputs[i].calvalue()))
        {
            loadswdisconnect=true;
        }
    } */
enum DisconnectUnits : byte
{
    finalshutoff,
    chargedisconnect,
    loaddisconnect,
    loadswdisconnect,
    DisconnectUnitsEnd
};

// struct to save analog value
struct AnalogValue
{
    unsigned int raw;                             // raw value as read from input
    unsigned int min;                             // min voltage on input
    unsigned int max;                             // max voltage on input
    void reset(bool min = true, bool max = true); // reset min and max values
};

/*    String print(byte id, bool name)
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
    }; */
/* // Apply Gain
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

        // Return final int */

// struct to save digital value
struct DigitalValue
{
    uint32_t raw;                // raw value as read from input
    bool plain();                // iput value changed to bool
    bool last;                   // last digital value
    void setvalue(uint32_t raw); // sets value
};

/* String print(byte id, bool name)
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
    }; */

// human readabel list of the signal IDs on the analog inputs
enum AnalogInputNumbers : byte
{
    AD_Shunt,       //
    MP_C1,          // voltage on C1
    MP_C2,          // voltage on C2
    MP_C3,          // voltage on C3
    MP_C4,          // voltage on C4
    AD_Load_sw,     // current running to the switched loads
    AD_Load,        // current running to all switched loads
    AD_Charge,      // current running from the changer to the battery
    MP_Load_sw_U,   // voltage on the switched loads
    MP_Load_U,      // voltage on the loads
    MP_Batt_U,      // voltage on the battery
    MP_Charge,      // voltage on the charger
    AD_Virtual_Gnd, //
    CPU_TEMP,       // Temperatur CPU
    VREF_INT,       // internal voltage refference
    AnalogInputNumbersEnd
};

// structure of a analog input
struct AnalogIn
{
    unsigned int pin = PNUM_NOT_DEFINED;      // the pin the input is conectet to
    int gain;                                 // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    String name;                              // the name of the input
    String unit;                              // the unit of the input e.g. V or °C
    struct Scale scale;                       // the used scale for the input. eg 0,5V = -200A and 2,5V = 200A
    struct Calibration cal;                   // values to calibrate the input after build via comandline
    struct AnalogValue rawvalue;              // contains the messured rawvalue
    struct Status finalshutoff;               // struct taht contains the limits and the status for the final shutoff
    struct Status chargedisconnect;           // struct taht contains the limits and the status to disconnect the charger
    struct Status loaddisconnect;             // struct taht contains the limits and the status to disconnect all loads
    struct Status loadswdisconnect;           // struct taht contains the limits and the status to disconnect the switched loads
    void setvalue(unsigned int newraw);       // sets value
    unsigned int rawv();                      // raw voltage on input
    int comvalue();                           // takes rawvalue to calculate compensatet raw value
    int scaledvalue();                        // takes compensated rawvalue and applys scale
    int calvalue();                           // takes scaled value to calcutate calibratet value
    String printvalue(bool printname = true); // gives back value as String with or wthout name.
};
extern struct AnalogIn analoginputs[AnalogInputNumbersEnd]; // contains all analog inputs

// human readabel list of the signal IDs on the digital inputs
enum DigitalInputNumbers : byte
{
    GPI_4, // gerneral purpose input 4
    GPI_2, // Load switched Switch
    GPI_3, // gerneral purpose input 3
    DB04,  // debug input 4
    DB03,  // debug input 3
    Temp,  // Temperatur Sensor
    GPI_1, // Main Switch
    DB01,  // debug input 1
    DB02,  //debug input 2
    DigitalInputNumbersEnd
};

// structure of a digital input
struct DigitalIn
{
    unsigned int pin;                         // the pin the input is conectet to
    String name;                              // the name of the input
    bool button;                              // is this a button?
    byte type;                                // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
    struct DigitalValue values;               // contains the messured values
    String printvalue(bool printname = true); // gives back value as String with or wthout name.
};
extern struct DigitalIn digitalinputs[]; // contains all digital inputs

/* // human readabel list of the signal IDs on the analog outputs
enum AnalogOutputNumbers : byte
{
};

// structure of a digital output
struct AnalogOut
{
    unsigned int pin; // the pin the output is conectet to
    String name;      // the name of the output
};
extern struct AnalogOut analogoutputs[];*/

// human readabel list of the signal IDs on the digital outputs
enum DigitalOutputNumbers : byte
{
    DB06,        // debug output 6
    LED5,        // LED 5
    LED4,        // LED 4
    LED3,        // LED 3
    LED2,        // LED 2
    LED1,        // LED 1
    DB05,        // debug output 5
    GPO_Charge,  // SSR Charge
    GPO_Load,    // SSR Load
    MR_On,       // Master Relais On
    MR_Off,      // Master Relais Off
    BU_C1,       // Balancer 1
    BU_C2,       // Balancer 2
    BU_C3,       // Balancer 3
    BU_C4,       // Balancer 4
    GPO_Load_sw, // SSR Load sw
    GPO_1,       // gerneral purpose output 1
    GPO_2,       // gerneral purpose output 2
    DB07,        // debug output 7
    GPO_3,       // Load disconnect
    GPO_4,       // Charge disconnect
    GPO_5,       // VE.Bus BMS Load disconnect
    GPO_6,       // VE.Bus BMS Charge disconnect
    DB08,        // debug output 8
    Vrev3V,      // Vref_int for shunt
    DigitalOutputNumbersEnd
};

// struct of a digital output
struct DigitalOut
{
    unsigned int pin;              // the pin the output is conectet to
    String name;                   // the name of the output
    byte reset;                    // the value of the output after reset
    byte type;                     // the mode the input is used. Exampels would be OUTPUT or OUTPUT_OPEN_DRAIN
    void setvalue(bool newraw);    // methode to change output
    void blink(unsigned int time); // methode to turn on output for given amount of time
    void toggel();                 // methode to turn on output for given amount of time
};
extern struct DigitalOut digitaloutputs[]; // contains all digital outputs

// stest the hardware up wile booting
void setuphardware();

// Stores the most reasoned command
extern String command;

#endif // SETUPHARDWARE_H