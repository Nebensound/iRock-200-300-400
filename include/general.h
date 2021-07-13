#ifndef IO_GENERAL_H
#define IO_GENERAL_H
#include <Arduino.h>

enum IOType : byte
{
    analoginput,
    digitalinput,
    digitaloutput,
    analogoutput
};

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
    int lowist = 0,           // x value of the lower point given
        lowref = 0,           // y value of the lower point given
        highist = 1,          // x value of the upper point given
        highref = 1;          // y value of the upper point given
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

// struct to save analog value
struct Value
{
    unsigned int raw;                             // raw value as read from input
    unsigned int min;                             // min voltage on input
    unsigned int max;                             // max voltage on input
    void reset(bool min = true, bool max = true); // reset min and max values
};
#endif // IO_GENERAL_H