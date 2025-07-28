/**
 * @file ModBus.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief
 *
 * Copyright (c) Nebensound GmbH 2022
 *
 */
#pragma once

#include <Signals.h>
#include <Pins.h>

namespace ModBus
{
    /**
     * @brief sets up ModBus
     *
     * @param interval The intervall the ModBus will update values.
     */
    void setup(unsigned int interval = 200, int id = 1);
} // namespace ModBus
