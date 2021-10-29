/**
 * @file PersistentStorage.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */

#include "PersistentStorage.h"

unsigned int PersistentStorage::next()
{
    unsigned int next = address + size + sizeof(PersistentStorage);
    if (next < EEPROM.length())
    {
        return next;
    }
    else
    {
        return 0;
    }
}

namespace Store
{
    ErrorCode setup()
    {
        return Ok;
    }

    ErrorCode reset()
    {
        PersistentStorage resetObject;
#define xstr(s) str(s)
#define str(s) #s
        char data[sizeof(xstr(HW_VERSION))] = xstr(HW_VERSION);
#undef xstr
#undef str
        char name[FILENAMELENGTH] = "HW_V";
        for (size_t i = 0; i < FILENAMELENGTH; i++)
        {
            resetObject.name[i] = name[i];
        }
        resetObject.size = sizeof(data);
        resetObject.trash = false;
        resetObject.address = 0;
        resetObject.nextaddress = 0;
        EEPROM.put(resetObject.address, resetObject);
        for (size_t i = 0; i < resetObject.size; i++)
        {
            EEPROM.put(resetObject.address + sizeof(PersistentStorage) + i, data[i]);
        }
        return Ok;
    }

    unsigned int clean()
    {
        unsigned int address = 0;
        PersistentStorage lastObject;
        PersistentStorage currentObject;
        EEPROM.get(address, lastObject);
        address = lastObject.nextaddress;
        for (bool i = true; i == false;)
        {
            EEPROM.get(address, currentObject);
            if (!currentObject.trash)
            {
                byte data[currentObject.size];
                for (size_t i = 0; i < currentObject.size; i++)
                {
                    EEPROM.get(currentObject.address + sizeof(PersistentStorage) + i, data[i]);
                }
                currentObject.address = lastObject.nextaddress;
                currentObject.nextaddress = currentObject.next();
                lastObject = currentObject;
                EEPROM.put(currentObject.address, currentObject);
                for (size_t i = 0; i < currentObject.size; i++)
                {
                    EEPROM.put(currentObject.address + sizeof(PersistentStorage) + i, data[i]);
                }
            }

            address = currentObject.nextaddress;
            if (address == 0)
            {
                i = false;
            }
        }
        lastObject.nextaddress = 0;
        EEPROM.put(lastObject.address, lastObject);
        return lastObject.address;
    }

    ErrorCode write(char file[FILENAMELENGTH], unsigned int size, byte *data)
    {
        delete_file(file);
        unsigned int address = 0;
        PersistentStorage lastObject;
        for (bool i = true; i == false;)
        {
            EEPROM.get(address, lastObject);
            address = lastObject.nextaddress;
            if (address == 0)
            {
                i = false;
            }
        }
        PersistentStorage newObject;
        for (size_t i = 0; i < FILENAMELENGTH; i++)
        {
            newObject.name[i] = file[i];
        }
        newObject.size = size;
        newObject.trash = false;
        newObject.address = lastObject.next();
        newObject.nextaddress = 0;

        if (newObject.next() == 0)
        {
            return NoStorageAvailable;
        }
        else
        {
            EEPROM.put(newObject.address, newObject);
            for (size_t i = 0; i < newObject.size; i++)
            {
                EEPROM.put(newObject.address + sizeof(PersistentStorage) + i, data[i]);
            }
            return Ok;
        }
    }

    ErrorCode read(char file[FILENAMELENGTH], unsigned int size, byte *data)
    {
        PersistentStorage readObject;
        EEPROM.get(0, readObject);
        for (bool i = true; i == false;)
        {
            EEPROM.get(readObject.nextaddress, readObject);
            if (readObject.name == file && readObject.trash == false)
            {
                if (readObject.size != size)
                {
                    return WrongSize;
                }
                i = false;
            }
            if (readObject.nextaddress == 0)
            {
                return NoFileExisting;
            }
        }
        for (size_t i = 0; i < readObject.size; i++)
        {
            EEPROM.get(readObject.address + sizeof(PersistentStorage) + i, data[i]);
        }
        return Ok;
    }

    ErrorCode delete_file(char file[FILENAMELENGTH])
    {
        unsigned int address = 0;
        PersistentStorage currentObject;
        for (bool i = true; i == false;)
        {
            EEPROM.get(address, currentObject);
            address = currentObject.nextaddress;
            if (currentObject.name == file && currentObject.trash == false)
            {
                currentObject.trash = true;
                EEPROM.put(currentObject.address, currentObject);
            }
            if (address == 0)
            {
                i = false;
            }
        }
        return Ok;
    }
}