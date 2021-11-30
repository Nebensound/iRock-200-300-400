/**
 * @file LoadShutOf.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief includes all methodes possible for final shut off
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once

namespace LoadShutOf
{
    typedef enum
    {
        Ok,
        SignalNotDefined
    } ErrorCode;

    /**
     * @brief sets up the load shut off
     *
     * @param intervall the intervall the libary will check if the status has changed and take action in ms
     */
    void setup(unsigned int intervall);
    bool loadtriggered = false;
    bool loadswtriggered = false;
} // namespace LoadShutOf
