/**
 * @file PersistentStorage.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once

#include <Arduino.h>
#include <HardwareVersion.h>
#include <EEPROM.h>
#include <vector>

#define FILENAMELENGTH 5 + 1

struct PersistentStorage
{
    char name[FILENAMELENGTH];
    unsigned int size;
    bool trash;
    unsigned int address;
    unsigned int nextaddress;
    unsigned int next();
};

typedef enum
{
    Ok,
    NoFileExisting,
    NoStorageAvailable,
    WrongSize
} ErrorCode;

namespace Store
{
    /**
     * @brief sets up Persistant storage
     *
     * @return ErrorCode
     */
    ErrorCode setup();

    /**
     * @brief writes new first storage object. CAUTION all objects will be removed!
     *
     * @return ErrorCode
     */
    ErrorCode reset();

    /**
     * @brief rewrites EEPROM and overrites entries that are marked as to delete
     *
     * @return address of last object
     */
    unsigned int clean();

    /**
     * @brief function to write data e.g. settings to EEPROM
     *
     * @param file Name of the file stored to EEPROM. Name needs to be equal or shorter 4 chars.
     * @param size the size of the stored content
     * @param data pointer to the actual data
     *
     * @return ErrorCode
     */
    ErrorCode write(char file[FILENAMELENGTH], unsigned int size, byte *data);

    /**
     * @brief function to read data e.g. settings to EEPROM
     *
     * @param file Name of the file stored to EEPROM. Name needs to be equal or shorter 4 chars.
     * @param size the size of the stored content
     * @param data pointer to the array that should be filled
     *
     * @return ErrorCode
     */
    ErrorCode read(char file[FILENAMELENGTH], unsigned int size, byte *data);

    /**
     * @brief function to delete a file
     *
     * @return ErrorCode
     */
    ErrorCode delete_file(char file[FILENAMELENGTH]);

} // namespace Store