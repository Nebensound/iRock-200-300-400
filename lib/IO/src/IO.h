#ifndef IO_H
#define IO_H
#include <Arduino.h>

#include "signaldef.h"

/* enum IOID : byte
{
#define X(SIGNAL) SIGNAL##ID,
    IOS_all
#undef X
        LastIOID
};

#include "storesettings.h"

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

    IO io[LastIOID]; */

#endif // IO_H