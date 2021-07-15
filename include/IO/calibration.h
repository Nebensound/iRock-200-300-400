#ifndef IO_CLIBRATION_H
#define IO_CLIBRATION_H
class calibration // class that stores the nessesary values for the calibration via comandline
{
private:
    int m_offset;          // offset added to the final value in the unit the input is in
    unsigned int m_factor; // factor the final value is multiblyed with
    int m_eeAddress;       // Adress in eeprom were the calibation is stored (first offset than fector)
public:
    calibration(int offset,                       // offset added to the final value in the unit the input is in
                unsigned int factor);             // factor the final value is multiblyed with
    calibration(unsigned int eeAddress);          // Adress in eeprom were the calibation is stored (first offset than fector)
    ~calibration();                               //
    void loadcal();                               // load calibration from EEPROM
    void reset();                                 // reset EEPROM to offset 0 and factor 10^DIGETS
    int calibrate(unsigned int value);                     // method to apply calipration th given value
    void setcal(int offset, unsigned int factor); // method to set the calibration to given values
    int setaddress(unsigned int eeAddress);      // method to change address after initiation
};

#endif // IO_CLIBRATION_H