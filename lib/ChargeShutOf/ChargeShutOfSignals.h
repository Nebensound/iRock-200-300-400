/**
 * @file ChargeShutOfSignals.h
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
 * @param Max if the value of the signal is bigger than Max charge shut of will trigger
 * @param Release if the value of the signal is smaller than Release charge shut of will return to default
 */
// clang-format off
#define ChargeShutOfSignalList \
    ChargeShutOfSignal(MP_Charge_U, 11, 99) \
    ChargeShutOfSignal(AD_Shunt, 200, 160) \
    ChargeShutOfSignal(AD_Charge, 200, 160) \
    ChargeShutOfSignal(MP_C1, 3.9, 3.5) \
    ChargeShutOfSignal(MP_C2, 3.9, 3.5) \
    ChargeShutOfSignal(MP_C3, 3.9, 3.5) \
    ChargeShutOfSignal(MP_C4, 3.9, 3.5) \
    ChargeShutOfSignal(MP_C4, 0, 1)
// clang-format on