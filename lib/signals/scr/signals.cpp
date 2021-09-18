#include "signals.h"

const signal signals[LastSignalID] PROGMEM =
    {
#define STR(VAR) #VAR
#define X(VAR) {VAR##_NAME, VAR##_UNIT, VAR##_S_TYPE, VAR##_DES},
        REVEAL(ALL_SIGNALS)
#undef X
#undef STR
};