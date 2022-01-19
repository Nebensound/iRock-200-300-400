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

    /**
     * @brief sets up the charge shut off
     *
     * @param interval the interval the libary will check if the status has changed and take action in ms
     */
    void setup(unsigned int interval);
    extern bool triggered;
} // namespace ChargeShutOff
