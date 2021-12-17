/**
 * @file ChargingSignals.h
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
 * @param min minimal offset to other cells to trigger
 * @param max maximal offset to other cells to trigger final shut of
 * @param absolutmax maximum cell voltage to trigger apropiate balancing unit
 */
// clang-format off
#define ChargingSignalList \
    ChargingSignal(MP_C1, BU_C1, 0.01, 0.1, 3.65) \
    ChargingSignal(MP_C2, BU_C2, 0.01, 0.1, 3.65) \
    ChargingSignal(MP_C3, BU_C3, 0.01, 0.1, 3.65) \
    ChargingSignal(MP_C4, BU_C4, 0.01, 0.1, 3.65)
// clang-format on