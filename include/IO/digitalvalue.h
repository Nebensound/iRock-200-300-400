#ifndef IO_DIGITALVALUE_H
#define IO_DIGITALVALUE_H
class digitalvalue
{
private:
    bool m_raw;
    bool m_last;
    bool m_input;
public:
    digitalvalue(bool raw=false, bool input =true);
    ~digitalvalue();
    bool getvalue();
    void setvalue(bool raw);
};

#endif // IO_DIGITALVALUE_H