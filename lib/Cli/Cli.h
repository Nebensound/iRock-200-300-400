#pragma once
#include <SimpleCLI.h>

extern SimpleCLI cli;

extern Command cmdHelp;
extern Command cmdRead;

namespace Cli
{
    /**
     * @brief sets up the cli
     *
     * @param speed the speed of the terminal
     * @param initial_wait if set true after the serial connets cpu will wait 2s
     */
    void setup(unsigned int speed, bool initial_wait = false);
} // namespace Cli
