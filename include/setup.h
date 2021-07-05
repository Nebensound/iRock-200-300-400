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

// version of the Software. set while build process.
extern const String version;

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
    AD_Charge,      // Current the battery is getting charged with
    AD_Load,        // Current the battery is getting discharged with
    AD_Load_sw,     // Current running to the switched load
    AD_Shunt,       // Sum of the current running in or out of the battery
    AD_Virtual_Gnd, // Electric potential of virtual ground
    CPU_TEMP,       // Temperature within the CPU
    MP_Batt_U,      // Electric potential of the battery pack
    MP_C1,          // Electric potential of the battery cell 1
    MP_C2,          // Electric potential of the battery cell 2
    MP_C3,          // Electric potential of the battery cell 3
    MP_C4,          // Electric potential of the battery cell 4
    MP_Charge,      // Electric potential of the charger
    MP_Load_sw_U,   // Electric potential at the switched load
    MP_Load_U,      // Electric potential at the load
    VREF_INT,       // Electric potential of the content voltage source within the processor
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
    Load_switched_Switch, // Button or switch that switches the switched load
    Main_Switch,          // Button or switch that switches the load
    DIP1,                 // Input of the dip switch on the PCB
    DIP2,                 // Input of the dip switch on the PCB
    DIP3,                 // Input of the dip switch on the PCB
    Temp,                 // Temperatur switch within the battery pack. True means termperature is ok
    DB01,                 // Debug input pin
    DB02,                 // Debug input pin
    DB03,                 // Debug input pin
    DB04,                 // Debug input pin
    DigitalInputNumbersEnd
};

// structure of a digital input
struct DigitalIn
{
    unsigned int pin;                         // the pin the input is conectet to
    bool invert;                              // is the value invertetd?
    String name;                              // the name of the input
    bool button;                              // is this a button?
    byte type;                                // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
    struct DigitalValue values;               // contains the messured values
    String printvalue(bool printname = true); // gives back value as String with or wthout name.
};
extern struct DigitalIn digitalinputs[]; // contains all digital inputs

// human readabel list of the signal IDs on the analog outputs
enum AnalogOutputNumbers : byte
{
    Vrev3V, // Internal reference voltage form the processor.
    AnalogOutputNumbersEnd
};

// structure of a digital output
struct AnalogOut
{
    unsigned int pin;                         // the pin the output is conectet to
    int gain;                                 // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    String name;                              // the name of the output
    String unit;                              // the unit of the input e.g. V or °C
    struct Scale scale;                       // the used scale for the input. eg 0,5V = -200A and 2,5V = 200A
    struct Calibration cal;                   // values to calibrate the input after build via comandline
    struct AnalogValue rawvalue;              // contains the messured rawvalue
    void getvalue(unsigned int newraw);       // sets value
    unsigned int rawv();                      // raw voltage on input
    int comvalue();                           // takes rawvalue to calculate compensatet raw value
    int scaledvalue();                        // takes compensated rawvalue and applys scale
    int calvalue();                           // takes scaled value to calcutate calibratet value
    String printvalue(bool printname = true); // gives back value as String with or wthout name.
};
extern struct AnalogOut analogoutputs[];

// human readabel list of the signal IDs on the digital outputs
enum DigitalOutputNumbers : byte
{
    BU_C1,                      // Output for balancing unit. True means unit is working.
    BU_C2,                      // Output for balancing unit. True means unit is working.
    BU_C3,                      // Output for balancing unit. True means unit is working.
    BU_C4,                      // Output for balancing unit. True means unit is working.
    Charge_disconnect,          // Disconnects the charger externaly. True means charger is disconnected.
    Charge_Disconnect_Alarm,    // Status of the charge disconnect alarm
    GPO_Charge,                 // Disconnects the charger on the PCB. True means charger is disconnected.
    GPO_Load,                   // Disconnects the load on the PCB. True means load is disconnected.
    GPO_Load_sw,                // Disconnects the switched load on the PCB. True means switched load is disconnected.
    LED1,                       // Status LED on PCB.
    LED2,                       // Status LED on PCB.
    LED3,                       // Status LED on PCB.
    LED4,                       // Status LED on PCB.
    LED5,                       // Status LED on PCB.
    Load_disconnect,            // Disconnects the load externaly. True means load is disconnected.
    Load_Disconnect_Alarm,      // Status of the load disconnect alarm
    Main_On,                    //
    MR_Off,                     // Turns the main relay of.
    MR_On,                      // Turns the main relay of.
    Sub_ON,                     //
    VE_Bus_BMSChargeDisconnect, // Disconnects the charger externaly. True means charger is disconnected.
    VE_Bus_BMSLoadDisconnect,   // Disconnects the load externaly. True means load is disconnected.
    GPO_1,                      // General Purpur output, individual programmable through DIP status.
    GPO_2,                      // General Purpur output, individual programmable through DIP status.
    GPO_3,                      // General Purpur output, individual programmable through DIP status.
    GPO_4,                      // General Purpur output, individual programmable through DIP status.
    DB05,                       // Debug output pin
    DB06,                       // Debug output pin
    DB07,                       // Debug output pin
    DB08,                       // Debug output pin
    DigitalOutputNumbersEnd
};

// struct of a digital output
struct DigitalOut
{
    unsigned int pin;              // the pin the output is conectet to
    bool invert;                   // is the value invertetd?
    String name;                   // the name of the output
    bool reset;                    // the value of the output after reset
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
