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
