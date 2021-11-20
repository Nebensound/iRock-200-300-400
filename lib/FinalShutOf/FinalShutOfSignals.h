/**
 * @file FinalShutOfSignals.h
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
 * @param Min if the value of the signal is smaller than Min final shut of will trigger
 * @param Max if the value of the signal is bigger than Max final shut of will trigger
 */
#define FinalShutOfSignalList                      \
    FinalShutOfSignal(AD_Shunt, -220.0, 220.0)     \
        FinalShutOfSignal(MP_C1, 2.6, 4.0)         \
            FinalShutOfSignal(MP_C2, 2.6, 4.0)     \
                FinalShutOfSignal(MP_C3, 2.6, 4.0) \
                    FinalShutOfSignal(MP_C4, 2.6, 4.0)