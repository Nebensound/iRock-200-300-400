#ifndef IO_H
#define IO_H
#include <Arduino.h>
#include "TaskManagerIO.h"
#include <ExecWithParameter.h>
#include "stm32yyxx_ll_adc.h"
#include "stm32l0xx_ll_system.h"
#include "setup.h"
#include "general.h"
#include "IO/names.h"
#include "IO/ids.h"
#include "IO/builderror.h"
#include "IO/scale.h"
#include "IO/calibration.h"
#include "IO/analogvalue.h"
#include "IO/digitalvalue.h"

class IO
{
private:
    byte m_pin;                        // the pin the input or output is conectet to
    const int m_gain;                  // the gain of the signal. Values under 0 are used as fraction: -2 for exampel will be 1/2
    const char *m_name;                // the name of the input
    const char m_unit[4];              // the unit of the input e.g. V or °C
    scale *m_scale;                    // the used scale for the input. eg 0,5V = -200A and 2,5V = 200A
    analogvalue *m_analogvalue;        // contains analog values
    digitalvalue *m_digitalvalue;      // contains digital values
    struct Status *m_finalshutoff;     // struct taht contains the limits and the status for the final shutoff
    struct Status *m_chargedisconnect; // struct taht contains the limits and the status to disconnect the charger
    struct Status *m_loaddisconnect;   // struct taht contains the limits and the status to disconnect all loads
    struct Status *m_loadswdisconnect; // struct taht contains the limits and the status to disconnect the switched loads
    const IOType m_iotype;             // the type of input/output
    const bool m_invert;               // is the value invertetd?
    bool m_button;                     // is this a button?
    byte m_physicaltype;               // the mode the input is used. Exampels would be INPUT, INPUT_PULLDOWN or INPUT_PULLUP
public:
    calibration *m_cal;                             // values to calibrate the input after build via comandline
    IO(const IOType iotype,                         //
       const char *name,                            //
       byte physicaltype,                           //
       byte pin,                                    //
       const char unit[4],                          //
       const int gain,                              //
       struct scale *scale = NULL,                  //
       analogvalue *analogvalue = NULL,             //
       calibration *cal = NULL);                    //setup function analog
    IO(const IOType iotype,                         //
       const char *name,                            //
       byte physicaltype,                           //
       byte pin,                                    //
       bool button,                                 //
       bool invert,                                 //
       digitalvalue *digitalvalue = NULL);          // setup function digital
    ~IO();                                          //
    const char *name();                             // methode to get name of IO
    void initpin();                                 // initialises pin
    void blink(unsigned int time);                  // methode to turn on output for given amount of time
    void update();                                  // will update the internal value for all inputs, does nothing for outputs
    byte gettype(bool physical = false);            // retunes the type of the IO
    int readanalogvalue();                          // readout data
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