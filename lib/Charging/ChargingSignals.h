/**
 * @file ChargingSignals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines the Signals and limits used
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */

/**
 * @brief list of all signals and their max and mins that will trigger final shut off
 *
 * @param SignalID signal id of the Signal
 * @param SignalID_BU BU attached to current
 * @param min minimal offset to other cells to trigger
 * @param max maximal offset to other cells to trigger final shut off
 */
// clang-format off
#define ChargingSignalList \
    ChargingSignal(MP_C1, BU_C1, 0.01, 0.1) \
    ChargingSignal(MP_C2, BU_C2, 0.01, 0.1) \
    ChargingSignal(MP_C3, BU_C3, 0.01, 0.1) \
    ChargingSignal(MP_C4, BU_C4, 0.01, 0.1)
// clang-format on