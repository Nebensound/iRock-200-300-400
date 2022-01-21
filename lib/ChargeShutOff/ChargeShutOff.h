/**
 * @file ChargeShutOff.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief includes all methodes possible for final shut off
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once

namespace ChargeShutOff
{
    typedef enum
    {
        Ok,
        SignalNotDefined
    } ErrorCode;

    void setup(unsigned int interval);

    extern bool triggered;
    extern bool triggered_extern;
    void trigger();
    void release();
} // namespace ChargeShutOff
