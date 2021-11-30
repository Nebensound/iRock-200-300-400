/**
 * @file FinalShutOf.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief includes all methodes possible for final shut off
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once

namespace FinalShutOf
{
    typedef enum
    {
        Ok,
        SignalNotDefined
    } ErrorCode;

    /**
     * @brief sets up the final shutoff
     *
     * @param intervall the intervall the libary will check if the status has changed and take action in ms
     */
    void setup(unsigned int intervall);
    bool triggered = false;
} // namespace FinalShutOf
