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

void setup()
{
    std::vector<PersistentStorage> objects;
    unsigned int adress = 0;
    for (bool i = true; i == false;)
    {
        PersistentStorage currentObject;
        EEPROM.get(adress, currentObject);
        adress = currentObject.next();
        objects.push_back(currentObject);
        if (currentObject.next() == 0)
        {
            i = false;
        }
    }
}

void write(char file[5], unsigned int size, byte *data)
{
    if (objects.back().next() == 0)
    {
        // zusammen kopieren
    }
    if (objects.back().next() != 0)
    {
        PersistentStorage currentObject;
        for (size_t i = 0; i < 5; i++)
        {
            currentObject.name[i] = file[i];
        }
        currentObject.size = size;
        currentObject.trash = false;
        currentObject.adress = objects.back().next();
        byte input[size];
        for (unsigned int i = 0; i < size; i++)
        {
            input[i] = data[i];
        }
        EEPROM.put(currentObject.adress, currentObject);
        for (size_t i = 0; i < currentObject.size; i++)
        {
            EEPROM.put(currentObject.adress + sizeof(PersistentStorage) + i, input[i]);
        }
    }
}

void read(char file[5], unsigned int size, byte *data)
{
    for (size_t i = 0; i < objects.size(); i++)
    {
        if (objects[i].name == file && !objects[i].trash)
        {
            PersistentStorage currentObject = objects[i];
            byte output[size];
            for (size_t i = 0; i < currentObject.size; i++)
            {
                EEPROM.get(currentObject.adress + sizeof(PersistentStorage) + i, output[i]);
            }
        }
    }
}
