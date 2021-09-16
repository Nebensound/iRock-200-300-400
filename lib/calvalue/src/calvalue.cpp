#include "calvalue.h"
#include "powint.h"
#include "storesettings.h"
#ifdef ARDUINO
#include "Arduino.h"
#endif // ARDUINO

caldata get(signalID id, byte digets){
    return setting::get(id, digets);
}

void cal::reset(signalID id, byte digets)
{
    caldata data;
    data.offset = 0;
    data.factor = powint10(digets);
    set(data, id, digets);
}

unsigned int cal::value(signalID id, unsigned int value, byte digets)
{
    caldata data;
    data = setting::get(id, digets);
    int64_t result;
    result = value * data.factor;
    result = result / digets;
    result = result + data.offset;

    return (unsigned int)result;
}

void cal::set(caldata data, signalID id, byte digets)
{
    setting::set(data, id, digets);
}
