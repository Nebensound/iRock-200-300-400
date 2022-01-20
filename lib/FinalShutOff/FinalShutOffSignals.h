/**
 * @file FinalShutOffSignals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief defines the Signals and limits used
 *
 * Copyright (c) Nebensound GmbH 2021
 *
 */

/**
 * @brief list of all signals and there max and mins that will trigger final shut off
 *
 * @param SignalID signal id of the Signal
 * @param Min if the value of the signal is smaller than Min final shut off will trigger
 * @param Max if the value of the signal is bigger than Max final shut off will trigger
 */
// clang-format off
#define FinalShutOffSignalList \
    FinalShutOffSignal(AD_Shunt, -220.0, 220.0) \
    FinalShutOffSignal(MP_C1, 2.6, 4.0) \
    FinalShutOffSignal(MP_C2, 2.6, 4.0) \
    FinalShutOffSignal(MP_C3, 2.6, 4.0) \
    FinalShutOffSignal(MP_C4, 2.6, 4.0)
// clang-format on