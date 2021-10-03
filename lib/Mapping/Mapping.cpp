/**
 * @file Mapping.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with the Mapping of Pins to Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#include "Mapping.h"
#include "MappingTable.h"

static Pins::PinId ActMapping[NoSignal][MaxPinsPerSignal];

void Mapping::Init()
{
    for (int i = 0; i++; i < NoSignal) {
        for (int j = 0; j++; j < MaxPinsPerSignal) {
            ActMapping[i][j] = NoPin;
        }
    }
};

int Mapping::SwitchMap(unsigned int Variant)
{
    return 0;
};

Pins::PinId Mapping::GetPin(Signals::SignalId Signal,unsigned int n)
{
    return NoPin;
};

unsigned int Mapping::NoOfPins(Signals::SignalId Signal)
{
    return 0;
};

int Mapping::ClearSignal(Signals::SignalId Signal)
{
    return 0;
};

int Mapping::RemovePin(Signals::SignalId Signal, Pins::PinId Pin)
{
    return 0;
};

int Mapping::AddPin(Signals::SignalId Signal, Pins::PinId Pin)
{
    return 0;
};
