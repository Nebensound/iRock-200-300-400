#include "IO.h"

IO io[LastIOID] = {
#define X(SIGNAL) SIGNAL##ID,
    ALL_IOS
#undef X
};

byte IOIO_SignalID[LastIOID];
#define X(SIGNAL) IOIO_SignalID[SIGNAL##IOID] = SIGNAL##SignalID;
ALL_IOS
#undef X

const IOdata iodata[LastIOID] PROGMEM =
    {
#define STR(VAR) #VAR
#define X(VAR) {VAR##_PIN, VAR##_GAIN, VAR##_INVERT, VAR##_TYPE, VAR##_SCALE, VAR##_GPIO},
        REVEAL(ALL_IOS)
#undef X
#undef STR
};

IO::IO(IOID id)
{
    m_id = id;
}

IO::~IO()
{
}
