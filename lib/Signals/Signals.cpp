/**
 * @file Signals.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Signals.h"
using namespace Signals;

const char *Signals::Name(SignalId Id)
{
    return SignalDefinition_Table[Id].Name;
};

const char *Signals::Description(SignalId Id)
{
    return SignalDefinition_Table[Id].Description;
};

const char *Signals::Unit(SignalId Id)
{
    return SignalDefinition_Table[Id].Unit;
};

SignalType Signals::Type(SignalId Id)
{
    return SignalDefinition_Table[Id].Type;
};

unsigned int Signals::NoOfPins(SignalId Id)
{
    unsigned int Pins = 0;
    if (SignalDefinition_Table[Id].Pin1 != NoPin)
        Pins++;
    if (SignalDefinition_Table[Id].Pin2 != NoPin)
        Pins++;
    if (SignalDefinition_Table[Id].Pin3 != NoPin)
        Pins++;
    if (SignalDefinition_Table[Id].Pin4 != NoPin)
        Pins++;
    if (SignalDefinition_Table[Id].Pin5 != NoPin)
        Pins++;
    return Pins;
};

const char *Signals::NameOfPin(SignalId Id, unsigned int PinNo)
{
    switch (PinNo)
    {
        case 0:
            return SignalDefinition_Table[Id].PinName1;
        case 1:
            return SignalDefinition_Table[Id].PinName2;
        case 2:
            return SignalDefinition_Table[Id].PinName3;
        case 3:
            return SignalDefinition_Table[Id].PinName4;
        case 4:
            return SignalDefinition_Table[Id].PinName5;
        default:
            return "----";
    }
};

PinId Signals::IdOfPin(SignalId Id, unsigned int PinNo)
{
    switch (PinNo)
    {
        case 0:
            return SignalDefinition_Table[Id].Pin1;
        case 1:
            return SignalDefinition_Table[Id].Pin2;
        case 2:
            return SignalDefinition_Table[Id].Pin3;
        case 3:
            return SignalDefinition_Table[Id].Pin4;
        case 4:
            return SignalDefinition_Table[Id].Pin5;
        default:
            return NoPin;
    }
};

PinType Signals::TypeOfPin(SignalId Id, unsigned int PinNo)
{
    switch (PinNo)
    {
        case 0:
            return SignalDefinition_Table[Id].PinType1;
        case 1:
            return SignalDefinition_Table[Id].PinType2;
        case 2:
            return SignalDefinition_Table[Id].PinType3;
        case 3:
            return SignalDefinition_Table[Id].PinType4;
        case 4:
            return SignalDefinition_Table[Id].PinType5;
        default:
            return NotUsed;
    }
};
