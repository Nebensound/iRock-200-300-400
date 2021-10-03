/**
 * @file Mapping.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Interface of the Mapping Library mapping Pins to Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include "Pins.h"
#include "Signals.h"

namespace Mapping
{
    const unsigned int MaxVariants = 8;
    const unsigned int MaxDynamicMappings = 30;

    void Init();
    int SwitchMap(unsigned int Variant);
    Pins::PinId GetPin(Signals::SignalId Signal,unsigned int n);
    unsigned int NoOfPins(Signals::SignalId Signal);
    int ClearSignal(Signals::SignalId Signal);
    int RemovePin(Signals::SignalId Signal, Pins::PinId Pin);
    int AddPin(Signals::SignalId Signal, Pins::PinId Pin);
}