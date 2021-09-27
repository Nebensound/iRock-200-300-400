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
    if ((Id >= 0) && (Id < NoSignal))
        return SignalTable[Id].Name;
    else
        return "NoSignal";
};

const char *Signals::Description(SignalId Id)
{
    if ((Id >= 0) && (Id < NoSignal))
        return SignalTable[Id].Description;
    else
        return "Not a Signal";
};

const char *Signals::Unit(SignalId Id)
{
    if ((Id >= 0) && (Id < NoSignal))
        return SignalTable[Id].Unit;
    else
        return "";
};

SignalType Signals::Type(SignalId Id)
{
    if ((Id >= 0) && (Id < NoSignal))
        return SignalTable[Id].Type;
    else
        return NotASignal;
};

const char *Signals::TypeName(SignalId Id)
{
    if ((Id >= 0) && (Id < NoSignal))
        switch (SignalTable[Id].Type)
        {
            case AnalogInput: return "AnalogInput";
            case AnalogOutput: return "AnalogOutput";
            case DigitalInput: return "DigitalInput";
            case DigitalOutput: return "DigitalOutput";
            case Switch: return "Switch";
            case Button: return "Button";
            default: return "NotASignal";
        }
    else
        return "NotASignal";
};
