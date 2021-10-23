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

std::vector<PersistentStorage> objects;

namespace Store
{
    void setup()
    {
        unsigned int adress = 0;
        for (bool i = true; i == false;)
        {
            PersistentStorage currentObject;
            EEPROM.get(adress, currentObject);
            adress = currentObject.next();
            objects.push_back(currentObject);
            if (currentObject.nextadress == 0)
            {
                i = false;
            }
        }
    }

    void reset()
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
        objects.clear();
        objects.push_back(resetObject);
        objects.shrink_to_fit();
        EEPROM.put(resetObject.adress, resetObject);
        for (size_t i = 0; i < resetObject.size; i++)
        {
            EEPROM.put(resetObject.adress + sizeof(PersistentStorage) + i, data[i]);
        }
    }

    void clean()
    {
        std::vector<PersistentStorage> newobjects;
        for (size_t i = 0; i < objects.size(); i++)
        {
            PersistentStorage currentObject = objects[i];
            if (!currentObject.trash)
            {
                newobjects.push_back(currentObject);
            }
        }
        objects.clear();
        objects.resize(newobjects.size());
        for (size_t i = 0; i < newobjects.size(); i++)
        {
            objects[i] = newobjects[i];
        }
        for (size_t i = 1; i < objects.size(); i++)
        {
            PersistentStorage currentObject = objects[i];
            PersistentStorage lastObject = objects[i - 1];
            if (currentObject.adress != lastObject.next())
            {
                byte data[currentObject.size];
                for (size_t i = 0; i < currentObject.size; i++)
                {
                    EEPROM.get(currentObject.adress + sizeof(PersistentStorage) + i, data[i]);
                }
                currentObject.adress = lastObject.next();
                lastObject.nextadress = currentObject.adress;
                EEPROM.put(lastObject.adress, lastObject);
                EEPROM.put(currentObject.adress, currentObject);
                for (size_t i = 0; i < currentObject.size; i++)
                {
                    EEPROM.put(currentObject.adress + sizeof(PersistentStorage) + i, data[i]);
                }
            }
        }
        objects[objects.size()].nextadress = 0;
    }

    void write(char file[FILENAMELENGTH], unsigned int size, byte *data)
    {
        if (objects.back().next() == 0)
        {
            clean();
        }
        if (objects.back().next() != 0)
        {
            delete_file(file);
            PersistentStorage currentObject;
            for (size_t i = 0; i < FILENAMELENGTH; i++)
            {
                currentObject.name[i] = file[i];
            }
            currentObject.size = size;
            currentObject.trash = false;
            currentObject.adress = objects.back().next();
            EEPROM.put(currentObject.adress, currentObject);
            for (size_t i = 0; i < currentObject.size; i++)
            {
                EEPROM.put(currentObject.adress + sizeof(PersistentStorage) + i, data[i]);
            }
        }
    }

    void read(char file[FILENAMELENGTH], unsigned int size, byte *data)
    {
        for (size_t i = 0; i < objects.size(); i++)
        {
            if (objects[i].name == file && !objects[i].trash && objects[i].size == size)
            {
                PersistentStorage currentObject = objects[i];
                for (size_t i = 0; i < currentObject.size; i++)
                {
                    EEPROM.get(currentObject.adress + sizeof(PersistentStorage) + i, data[i]);
                }
            }
        }
    }

    void delete_file(char file[FILENAMELENGTH])
    {
        for (size_t i = 0; i < objects.size(); i++)
        {
            PersistentStorage currentObject = objects[i];
            if (file == currentObject.name)
            {
                currentObject.trash = true;
                objects[i] = currentObject;
                EEPROM.put(currentObject.adress, currentObject);
            }
        }
    }
}