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
 * @param Mode  0 = no comparason
 *              1 = min
 *              2 = max
 *              3 = min and max
 * @param Min if the value of the signal is smaller than Min final shut off will trigger
 * @param Max if the value of the signal is bigger than Max final shut off will trigger
 */
// clang-format off
//                     ID           Mode        Min     Min_Release Max     Max_Release
#define FinalShutOffSignalList \
    FinalShutOffSignal(AD_Shunt,    AllCompare, -200.0, -200.0,     200.0,  200.0) \
    FinalShutOffSignal(MP_C1,       AllCompare, 2.6,    2.6,        4.0,    4.0) \
    FinalShutOffSignal(MP_C2,       AllCompare, 2.6,    2.6,        4.0,    4.0) \
    FinalShutOffSignal(MP_C3,       AllCompare, 2.6,    2.6,        4.0,    4.0) \
    FinalShutOffSignal(MP_C4,       AllCompare, 2.6,    2.6,        4.0,    4.0)
// clang-format on