#include "IO.h"
#include "signaldef.h"
//#include "signaldef.h"

IO::IO(IOID id)
{
    m_id = id;
}

IO::~IO()
{
}

IO io[LastIOID] = {
#define X(SIGNAL) SIGNAL##ID,
    IOS_all
#undef X
};
