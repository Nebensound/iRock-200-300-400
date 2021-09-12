#ifndef IO_ANALOGVALUE_H
#define IO_ANALOGVALUE_H
#include <climits>

enum Datatype
{
    RAW,
    CAL,
    SCA,
    VAL,
    MIN,
    MAX,
    MEAN
};

class analogvalue
{
private:
    unsigned int m_raw;  // raw value as read from input
    unsigned int m_min;  // min voltage on input
    unsigned int m_max;  // max voltage on input
    unsigned int m_mean; // mean voltage on input
    bool m_input;

public:
    analogvalue(unsigned int raw = 0, bool input = true);
    ~analogvalue();
    void reset(bool min = true, bool max = true, bool mean = true);
    unsigned int getvalue(Datatype type = VAL);
    void setvalue(unsigned int raw);
};

#endif // IO_ANALOGVALUE_H