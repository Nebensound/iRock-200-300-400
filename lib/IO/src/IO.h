#ifndef IO_H
#define IO_H
#include "Arduino.h"
#include "scalevalue.h"

enum IOType : byte
{
    analoginput,
    digitalinput,
    digitaloutput,
    analogoutput
};

enum IOPType : byte
{
    analoginput,
    digitalinput,
    digitaloutput,
    analogoutput
};

struct IOdata
{
    byte m_pin;            // the pin the input or output is conectet to
    const int m_gain;      // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    const char *m_name;    // the name of the input
    const char m_unit[4];  // the unit of the input e.g. V or °C
    const IOType m_iotype; // the type of input/output
    const bool m_invert;   // is the value invertetd?
    const IOPType m_physicaltype;   // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
    scaledata scale;       // scale of the value
    

};

namespace IO
{
    void init(IOdata pin, bool print = true); // initialises pin
} // namespace IO

class IO
{
private:
    const struct IOdata *m_data;       // all constant data for this signal
    analogvalue *m_analogvalue;        // contains analog values
    digitalvalue *m_digitalvalue;      // contains digital values
    struct Status *m_finalshutoff;     // struct taht contains the limits and the status for the final shutoff
    struct Status *m_chargedisconnect; // struct taht contains the limits and the status to disconnect the charger
    struct Status *m_loaddisconnect;   // struct taht contains the limits and the status to disconnect all loads
    struct Status *m_loadswdisconnect; // struct taht contains the limits and the status to disconnect the switched loads
    bool m_button;                     // is this a button?

public:
    calibration *m_cal;                 // values to calibrate the input after build via comandline
    struct scale *m_scale;              // the used scale for the input. eg 0,5V = -200A and 2,5V = 200A
    IO(const struct IOdata *data,       //
       analogvalue *analogvalue = NULL, //
       calibration *cal = NULL);        //setup function analog
    IO(const struct IOdata *data,       //
       digitalvalue *digitalvalue = NULL,
       bool button = NULL);                         // setup function digital
    ~IO();                                          //
    const char *name();                             // methode to get name of IO
    void initpin(bool print = true);                // initialises pin
    void blink(unsigned int time = 1000);           // methode to turn on output for given amount of time
    void update();                                  // will update the internal value for all inputs, does nothing for outputs
    byte gettype(bool physical = false);            // retunes the type of the IO
    int getanalogvalue(byte type = VAL);            // readout analog data calibrated and scaled
    bool getdigitalvalue();                         // readout digital data
    void print(bool name = true, bool unit = true); // prints current value to Serial

    /*void setvalue(unsigned int newraw);       // sets value
    void getvalue(unsigned int newraw);       // sets value
    unsigned int rawv();                      // raw voltage on input
    int comvalue();                           // takes rawvalue to calculate compensatet raw value
    int scaledvalue();                        // takes compensated rawvalue and applys scale
    int calvalue();                           // takes scaled value to calcutate calibratet value
    String printvalue(bool printname = true); // gives back value as String with or wthout name.
    void toggel();                            // methode to change walue of output */
};
#endif // IO_H