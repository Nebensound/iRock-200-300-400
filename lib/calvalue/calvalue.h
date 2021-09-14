#ifndef CALVALUE_H
#define CALVALUE_H
class cal // class that stores the nessesary values for the calibration via comandline
{
private:
    int getoffset();                     // offset added to the final value in the unit the input is in
    unsigned int getfactor();            // factor the final value is multiblyed with
    void setoffset(int offset);          // offset added to the final value in the unit the input is in
    void setfactor(unsigned int factor); // factor the final value is multiblyed with
public:
    cal(unsigned int eeAddress);          // Adress in eeprom were the calibation is stored (first offset than fector)
    ~cal();                               //
    void reset();                                 // reset EEPROM to offset 0 and factor 10^DIGETS
    unsigned int value(unsigned int value);   // method to apply calipration th given value
    void set(int offset, unsigned int factor); // method to set the calibration to given values
};

#endif // CALVALUE_H