#include "IO.h"

IO::IO(const IOType iotype,
       const char *name,
       byte physicaltype,
       const char unit[4],
       const int gain,
       scale scale,
       const unsigned int resetvaluean)
    : m_gain{gain},
      m_name{name},
      m_unit{"v"},
      m_iotype{iotype},
      m_invert{NULL},
      m_resetvaluedi{NULL},
      m_scale{scale},
      m_physicaltype{physicaltype},
      m_resetvaluean{resetvaluean}
{
}

IO::IO(const IOType iotype,
       const char *name,
       byte physicaltype,
       bool button,
       const bool resetvaluedi)
    : m_gain{NULL},
      m_name{name},
      m_unit{NULL},
      m_iotype{iotype},
      m_invert{false},
      m_resetvaluedi{resetvaluedi},
      m_physicaltype{physicaltype},
      m_resetvaluean{NULL},
      m_button{button}
{
}

IO::~IO() {}

void IO::setvalue(unsigned int newraw) {}