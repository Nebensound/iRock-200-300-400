/**
 * @file Charging.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief includes all methodes possible for final shut off
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once

namespace Charging
{
    typedef enum
    {
        Ok,
    } ErrorCode;

    /**
     * @brief sets up the charge shut off
     *
     * @param interval the interval the libary will check if the status has changed and take action in ms
     * @param parallel how many BU units may be turned on at any given time. (max 3, default 1)
     * @param recover if set the bu units will not run at all times, but instead well make a break for the set amount of ms vor the cellvoltages to stabilize.
     */
    void setup(unsigned int interval, unsigned int parallel = 1, unsigned int recover = 0);
    extern bool active;
    extern unsigned int parallelBalance;
    extern unsigned int recovertime;
} // namespace Charging
