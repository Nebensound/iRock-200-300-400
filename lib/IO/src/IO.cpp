#include "IO.h"

IO::IO(IOID id)
{
    m_id = id;
}

IO::~IO()
{
}

#define X(SIGNAL) IO SIGNAL##(SIGNAL##ID);
    IOS
#undef X

IO io[LastIOID] = {
#define X(SIGNAL) SIGNAL,
    IOS
#undef X
}