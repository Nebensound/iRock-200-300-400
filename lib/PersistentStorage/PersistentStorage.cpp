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
    unsigned int next = adress + size + sizeof(PersistentStorage);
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
        resetObject.adress = 0;
        resetObject.nextadress = 0;
        EEPROM.put(resetObject.adress, resetObject);
        for (size_t i = 0; i < resetObject.size; i++)
        {
            EEPROM.put(resetObject.adress + sizeof(PersistentStorage) + i, data[i]);
        }
        return Ok;
    }

    unsigned int clean()
    {
        unsigned int adress = 0;
        PersistentStorage lastObject;
        PersistentStorage currentObject;
        EEPROM.get(adress, lastObject);
        adress = lastObject.nextadress;
        for (bool i = true; i == false;)
        {
            EEPROM.get(adress, currentObject);
            if (!currentObject.trash)
            {
                byte data[currentObject.size];
                for (size_t i = 0; i < currentObject.size; i++)
                {
                    EEPROM.get(currentObject.adress + sizeof(PersistentStorage) + i, data[i]);
                }
                currentObject.adress = lastObject.nextadress;
                currentObject.nextadress = currentObject.next();
                lastObject = currentObject;
                EEPROM.put(currentObject.adress, currentObject);
                for (size_t i = 0; i < currentObject.size; i++)
                {
                    EEPROM.put(currentObject.adress + sizeof(PersistentStorage) + i, data[i]);
                }
            }

            adress = currentObject.nextadress;
            if (adress == 0)
            {
                i = false;
            }
        }
        lastObject.nextadress = 0;
        EEPROM.put(lastObject.adress, lastObject);
        return lastObject.adress;
    }

    ErrorCode write(char file[FILENAMELENGTH], unsigned int size, byte *data)
    {
        delete_file(file);
        unsigned int adress = 0;
        PersistentStorage lastObject;
        for (bool i = true; i == false;)
        {
            EEPROM.get(adress, lastObject);
            adress = lastObject.nextadress;
            if (adress == 0)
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
        newObject.adress = lastObject.next();
        newObject.nextadress = 0;

        if (newObject.next() == 0)
        {
            return NoStorageAvailable;
        }
        else
        {
            EEPROM.put(newObject.adress, newObject);
            for (size_t i = 0; i < newObject.size; i++)
            {
                EEPROM.put(newObject.adress + sizeof(PersistentStorage) + i, data[i]);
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
            EEPROM.get(readObject.nextadress, readObject);
            if (readObject.name == file && readObject.trash == false)
            {
                if (readObject.size != size)
                {
                    return WrongSize;
                }
                i = false;
            }
            if (readObject.nextadress == 0)
            {
                return NoFileExisting;
            }
        }
        for (size_t i = 0; i < readObject.size; i++)
        {
            EEPROM.get(readObject.adress + sizeof(PersistentStorage) + i, data[i]);
        }
        return Ok;
    }

    ErrorCode delete_file(char file[FILENAMELENGTH])
    {
        unsigned int adress = 0;
        PersistentStorage currentObject;
        for (bool i = true; i == false;)
        {
            EEPROM.get(adress, currentObject);
            adress = currentObject.nextadress;
            if (currentObject.name == file && currentObject.trash == false)
            {
                currentObject.trash = true;
                EEPROM.put(currentObject.adress, currentObject);
            }
            if (adress == 0)
            {
                i = false;
            }
        }
        return Ok;
    }
}