#include "allsignals.h"

Allsignals::Allsignals()
{
}

Allsignals::~Allsignals()
{
}

const Signal signaldata[LastSignalID] PROGMEM =
    {
#define STR(VAR) #VAR
#define X(VAR) {VAR##_NAME, VAR##_UNIT, VAR##_S_TYPE, VAR##_DES},
        REVEAL(ALL_SIGNALS)
#undef X
#undef STR
};

Signalvalues signalvalues[LastIOID];

Allsignals allsignals;