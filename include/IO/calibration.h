#ifndef IO_CLIBRATION_H
#define IO_CLIBRATION_H
class calibration // class that stores the nessesary values for the calibration via comandline
{
private:
    int getoffset();                     // offset added to the final value in the unit the input is in
    unsigned int getfactor();            // factor the final value is multiblyed with
    void setoffset(int offset);          // offset added to the final value in the unit the input is in
    void setfactor(unsigned int factor); // factor the final value is multiblyed with
    const unsigned int m_eeAddress;      // Adress in eeprom were the calibation is stored (first offset than fector)
public:
    calibration(unsigned int eeAddress);          // Adress in eeprom were the calibation is stored (first offset than fector)
    ~calibration();                               //
    void reset();                                 // reset EEPROM to offset 0 and factor 10^DIGETS
    unsigned int calibrate(unsigned int value);   // method to apply calipration th given value
    void setcal(int offset, unsigned int factor); // method to set the calibration to given values
};

#endif // IO_CLIBRATION_H