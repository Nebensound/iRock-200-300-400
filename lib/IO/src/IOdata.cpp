#include "IO.h"

#define VREF_INT_EXTERN 0x7

const IOdata iodata[LastIOID] PROGMEM =
    {
        #define STR(VAR) #VAR
#define X(VAR) {VAR##_PIN, #VAR, VAR##_TYPE, VAR##_GAIN, VAR##_UNIT, VAR##_INVERT, VAR##_DES, VAR##_GPIO},
        REVEAL(IOS_all)
#undef X
#undef STR
};