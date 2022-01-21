/**
 * @file LoadShutOff.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief includes all methodes possible for final shut off
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once

namespace LoadShutOff
{
    typedef enum
    {
        Ok,
        SignalNotDefined
    } ErrorCode;

    /**
     * @brief sets up the load shut off
     *
     * @param interval the interval the libary will check if the status has changed and take action in ms
     */
    void setup(unsigned int interval);
    extern bool loadtriggered;
    extern bool loadswtriggered;
    extern bool loadtriggered_extern;
    extern bool loadswtriggered_extern;

    void trigger();
    void release();
    void trigger_sw();
    void release_sw();
} // namespace LoadShutOff
