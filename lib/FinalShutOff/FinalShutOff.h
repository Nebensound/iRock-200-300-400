/**
 * @file FinalShutOff.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief includes all methodes possible for final shut off
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once

namespace FinalShutOff
{
    typedef enum
    {
        Ok,
        SignalNotDefined
    } ErrorCode;

    /**
     * @brief sets up the final shutoff
     *
     * @param interval the interval the libary will check if the status has changed and take action in ms
     */
    void setup(unsigned int interval);
    extern bool triggered;
    extern bool triggered_extern;
    void trigger();
} // namespace FinalShutOff
