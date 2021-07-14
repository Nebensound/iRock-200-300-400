#ifndef IO_CLIBRATION_H
#define IO_CLIBRATION_H
class calibration // class that stores the nessesary values for the calibration via comandline
{
private:
    int m_offset;          // offset added to the final value in the unit the input is in
    unsigned int m_factor; // factor the final value is multiblyed with
    int m_eeAddress;       // Adress in eeprom were the calibation is stored (first offset than fector)
public:
    calibration(int offset,           // offset added to the final value in the unit the input is in
                unsigned int factor); // factor the final value is multiblyed with
    calibration(int eeAddress);       // Adress in eeprom were the calibation is stored (first offset than fector)
    ~calibration();                   //
    int calibrate(int value);         // method to apply calipration th given value
};

#endif // IO_CLIBRATION_H