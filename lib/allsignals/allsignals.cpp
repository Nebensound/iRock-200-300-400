#include "allsignals.h"

const SignaldataFixed signaldataFI[LastSignalID] PROGMEM =
    {
#define STR(VAR) #VAR
#define X(VAR) {VAR##_NAME, VAR##_UNIT, VAR##_S_TYPE, VAR##_DES},
        REVEAL(ALL_SIGNALS)
#undef X
#undef STR
};

SignaldataFlex signaldataFL[LastIOID];

Allsignals allsignals;

Allsignals::Allsignals()
{
}

Allsignals::~Allsignals()
{
}

int read(SignalID id, Analogvaluetype type)
{
    switch (signaldataFI[id].m_stype)
    {
    case analoginput:

    case digitalinput:
        /* code */
        break;
    case analogoutput:
    case digitaloutput:
        /* code */
        break;

    default:
        break;
    }
}
bool read(SignalID id);                      // read digital data
bool write(SignalID id, unsigned int value); // write analog data
bool write(SignalID id, bool value);         // write digital data
Signaldata info(SignalID id);                // all info to the signal in one struct
bool button(SignalID id, bool istbutton);    // change inputtype for signal between button and switch