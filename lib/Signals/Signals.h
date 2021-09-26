/**
 * @file Signals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Interface of the Signals Library defining all Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include <Arduino.h>
#include "SignalDefinition.h"

namespace Signals
{
    typedef SignalDefinition_Id SignalId;
    typedef SignalDefinition_Type SignalType;
    typedef SignalDefinition_PinId PinId;
    typedef SignalDefinition_PinType PinType;

    const char *Name(SignalId Id);
    const char *Description(SignalId Id);
    const char *Unit(SignalId Id);
    SignalType Type(SignalId Id);
    unsigned int NoOfPins(SignalId Id);
    const char *NameOfPin(SignalId Id, unsigned int PinNo);
    PinId IdOfPin(SignalId Id, unsigned int PinNo);
    PinType TypeOfPin(SignalId Id, unsigned int PinNo);

    // int read(SignalID id, Analogvaluetype type, bool print);
    // bool read(SignalID id, bool print);
    // bool write(SignalID id, unsigned int value);
    // bool write(SignalID id, bool value);
    // void digitalwrite(SignalID id, bool value);
    // bool readDigital(SignalID id, bool last=false);
    // bool button(SignalID id, bool istbutton);
    // bool button(SignalID id);
    // void blink(SignalID id, unsigned int time, bool continues = false);
}