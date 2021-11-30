/**
 * @file LoadShutOfSignals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines the Signals and limits used
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */

/**
 * @brief list of all signals and there max and mins that will trigger final shut of
 *
 * @param SignalID signal id of the Signal
 * @param Min if the value of the signal is smaller than Min load shut of will trigger
 * @param Release if the value of the signal is bigger than Release load shut of will return to default
 * @param Min_sw if the value of the signal is smaller than Min switched load shut of will trigger
 * @param Release_sw if the value of the signal is bigger than Release switched load shut of will return to default
 */
// clang-format off
#define LoadShutOfSignalList \
    LoadShutOfSignal(AD_Shunt, -200.0, -160.0, -180.0, -160.0) \
    LoadShutOfSignal(AD_Load_sw, -55.0, -45.0, -50.0, -40.0) \
    LoadShutOfSignal(MP_C1, 2.8, 3.2, 2.9, 3.3) \
    LoadShutOfSignal(MP_C2, 2.8, 3.2, 2.9, 3.3) \
    LoadShutOfSignal(MP_C3, 2.8, 3.2, 2.9, 3.3) \
    LoadShutOfSignal(MP_C4, 2.8, 3.2, 2.9, 3.3)
// clang-format on