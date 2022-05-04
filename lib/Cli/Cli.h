/**
 * @file Cli.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */
#pragma once
#include <SimpleCLI.h>

namespace Cli
{
    extern SimpleCLI cli;

    extern Command cmdHelp;
    extern Command cmdRead;
    extern Command cmdWrite;
    extern Command cmdConfig;
    extern Command cmdInfo;

    extern bool printErrors;
    extern bool printWarnings;
    extern bool printInfos;

    /**
     * @brief sets up the cli
     *
     * @param speed the speed of the terminal
     * @param initial_wait if set true after the serial connects cpu will wait 2s
     */
    void setup(unsigned int speed, bool initial_wait = false, bool errors = true, bool warnings = false, bool infos = false);

    void start(String greetings = "");

    /**
     * @brief prints to CLI
     *
     * @param meassage
     */
    void print(String meassage);

    /**
     * @brief prints error to CLI
     *
     * @param meassage
     */
    void printError(String meassage);

    /**
     * @brief prints jason to CLI
     *
     * @param meassage
     */
    void printJson(String meassage);

    /**
     * @brief prints warning to CLI
     *
     * @param meassage
     */
    void printWarning(String meassage);

    /**
     * @brief prints warning to CLI
     *
     * @param meassage
     */
    void printInfo(String meassage);

} // namespace Cli
