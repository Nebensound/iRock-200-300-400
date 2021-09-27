/**
 * @file Pins.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with Pins
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Pins.h"
using namespace Pins;

const char *Pins::Name(PinId Id)
{
    if ((Id >= 0) && (Id < NoPin))
        return PinTable[Id].Name;
    else
        return "NoPin";
};

const char *Pins::Description(PinId Id)
{
    if ((Id >= 0) && (Id < NoPin))
        return PinTable[Id].Description;
    else
        return "Not a Pin";
};

PinType Pins::Type(PinId Id)
{
    if ((Id >= 0) && (Id < NoPin))
        return PinTable[Id].Type;
    else
        return NotAPin;
};

const char *Pins::TypeName(PinId Id)
{
    if ((Id >= 0) && (Id < NoPin))
        switch (PinTable[Id].Type)
        {
            case AnalogInputPin: return "AnalogInputPin";
            case AnalogOutputPin: return "AnalogOutputPin";
            case DigitalInputPin: return "DigitalInputPin";
            case DigitalInputPullUpPin: return "DigitalInputPullUpPin";
            case DigitalInputPullDownPin: return "DigitalInputPullDownPin";
            case DigitalOutputPin: return "DigitalOutputPin";
            case VrefIntExternPin: return "VrefIntExternPin";
            default: return "NotAPin";
        }
    else
        return "NotAPin";
};
