/**
 * @file PersistentStorage.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */

#include <Arduino.h>
#include <HardwareVersion.h>
#include <EEPROM.h>
#include <vector>

#define FILENAMELENGTH 4 + 1

struct PersistentStorage
{
    char name[FILENAMELENGTH];
    unsigned int size;
    bool trash;
    unsigned int adress;
    unsigned int nextadress;
    unsigned int next();
};

namespace Store
{
    /**
     * @brief sets up Store (currently empty)
     *
     */
    void setup();

    /**
     * @brief writes new first storage object. CAUTION all objects will be removed!
     *
     */
    void reset();

    /**
     * @brief rewrites EEPROM and overrites entrys that are marked as to delete
     *
     * @return adress of last object
     */
    unsigned int clean();

    /**
     * @brief function to write data e.g. settings to EEPROM
     *
     * @param file Name of the file stored to EEPROM. Name needs to be equal or shorter 4 chars.
     * @param size the size of the sored content
     * @param data pointer to the actual data
     */
    void write(char file[FILENAMELENGTH], unsigned int size, byte *data);

    /**
     * @brief function to read data e.g. settings to EEPROM
     *
     * @param file Name of the file stored to EEPROM. Name needs to be equal or shorter 4 chars.
     * @param size the size of the sored content
     * @param data pointer to the array that should be filled
     */
    void read(char file[FILENAMELENGTH], unsigned int size, byte *data);

    /**
     * @brief function to delet a file
     */
    void delete_file(char file[FILENAMELENGTH]);

} // namespace Store