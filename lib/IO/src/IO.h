#ifndef IO_H
#define IO_H
#include <Arduino.h>
#include "storesettings.h"

#ifdef ARDUINO_IROCK_V1
#include "variant_IROCK_V1.h"
#endif // ARDUINO_IROCK_V1

#ifdef ARDUINO_IROCK_V1_1
#include "variant_IROCK_V1_1.h"
#endif // ARDUINO_IROCK_V1

#ifdef ARDUINO_IROCK_V2
#include "variant_IROCK_V2.h"
#endif // ARDUINO_IROCK_V1

#include "listofio.h"

enum IOID : byte
{
#define X(SIGNAL) SIGNAL##ID,
    IOS_all
#undef X
        LastIOID
};

class IO
{
private:
    IOID m_id; // ID of the Signal
    union data
    {
        struct analog
        {
            unsigned int m_raw;
            unsigned int m_min;
            unsigned int m_mean;
            unsigned int m_max;
        };

        struct digital
        {
            bool m_raw;
            bool m_last;
        };
    };

public:
    IO(IOID id);
    ~IO();
    settingID getsettingsid();
};

#define X(SIGNAL) IO SIGNAL;
IOS_all
#undef X

    IO io[LastIOID];

#endif // IO_H