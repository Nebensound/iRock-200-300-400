#include "allsignals.h"

SignalID IOID_to_SignalID[LastIOID] = {
#define X(SIGNAL) SIGNAL##SignalID,
    ALL_IOS
#undef X
};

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

IOID getIOID(SignalID id)
{
    for (byte i = 0; i < LastIOID; i++)
    {
        if (IOID_to_SignalID[i] == id)
            return (IOID)i;
    }
    return LastIOID;
}
SignalID getSignalID(IOID id)
{
    return IOID_to_SignalID[id];
}

Allsignals::Allsignals()
{
}

Allsignals::~Allsignals()
{
}

int read(SignalID id, Analogvaluetype type)
{
    /* switch (signaldataFI[id].m_stype)
    {
    case SignalType::analoginput:
        IOID ioid = getIOID(id);
        return signaldataFL[ioid].value.analog.m_mean;
    case SignalType::digitalinput:
        break;
    case SignalType::analogoutput:
    case SignalType::digitaloutput:
        break;

    default:
        break;
    } */
}
bool read(SignalID id);                      // read digital data
bool write(SignalID id, unsigned int value); // write analog data
bool write(SignalID id, bool value);         // write digital data
Signaldata info(SignalID id);                // all info to the signal in one struct
bool button(SignalID id, bool istbutton);    // change inputtype for signal between button and switch