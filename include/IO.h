#ifndef IO_H
#define IO_H
#include <Arduino.h>
#include "setup.h"
#include "general.h"
#include "IO/names.h"
#include "IO/ids.h"
#include "IO/builderror.h"
#include "IO/data.h"
#include "IO/scale.h"

class IO
{
private:
    byte m_pin;                        // the pin the input or output is conectet to
    const int m_gain;                  // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    const char *m_name;                // the name of the input
    const char m_unit[4];              // the unit of the input e.g. V or °C
    scale m_scale;                     // the used scale for the input. eg 0,5V = -200A and 2,5V = 200A
    struct calibration *m_cal;         // values to calibrate the input after build via comandline
    struct Value *m_rawvalue;          // contains the messured rawvalue
    struct Status *m_finalshutoff;     // struct taht contains the limits and the status for the final shutoff
    struct Status *m_chargedisconnect; // struct taht contains the limits and the status to disconnect the charger
    struct Status *m_loaddisconnect;   // struct taht contains the limits and the status to disconnect all loads
    struct Status *m_loadswdisconnect; // struct taht contains the limits and the status to disconnect the switched loads
    const IOType m_iotype;             // the type of input/output
    const bool m_invert;               // is the value invertetd?
    bool m_button;                     // is this a button?
    byte m_physicaltype;               // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
    const bool m_resetvaluedi;         // the value of the output after reset
    const unsigned int m_resetvaluean; // the value of the output after reset
public:
    IO(const IOType iotype,                               //
       const char *name,                                  //
       byte physicaltype,                                 //
       const char unit[4],                                //
       const int gain,                                    //
       struct scale scale = SCALE(0, 0, 1, 1, DIGETS, 0), //
       const unsigned int resetvaluean = NULL);           // setup function
    IO(const IOType iotype,                               //
       const char *name,                                  //
       byte physicaltype,                                 //
       bool button,                                       //
       const bool resetvaluedi = NULL);                   // setup function
    ~IO();                                                //
    void setvalue(unsigned int newraw);                   // sets value
    void getvalue(unsigned int newraw);                   // sets value
    unsigned int rawv();                                  // raw voltage on input
    int comvalue();                                       // takes rawvalue to calculate compensatet raw value
    int scaledvalue();                                    // takes compensated rawvalue and applys scale
    int calvalue();                                       // takes scaled value to calcutate calibratet value
    String printvalue(bool printname = true);             // gives back value as String with or wthout name.
    void blink(unsigned int time);                        // methode to turn on output for given amount of time
    void toggel();                                        // methode to change walue of output
};

// arry with pointers to all IO objects used
extern IO *ios[lastIOID];
#endif // IO_H