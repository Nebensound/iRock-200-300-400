/**
 * @file ChargeShutOffSignals.h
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
 * @param Max if the value of the signal is bigger than Max charge shut off will trigger
 * @param Release if the value of the signal is smaller than Release charge shut off will return to default
 */
// clang-format off
#define ChargeShutOffSignalList \
    ChargeShutOffSignal(AD_Shunt,   200,    160) \
    ChargeShutOffSignal(AD_Charge,  200,    160) \
    ChargeShutOffSignal(MP_C1,      3.9,    3.65) \
    ChargeShutOffSignal(MP_C2,      3.9,    3.65) \
    ChargeShutOffSignal(MP_C3,      3.9,    3.65) \
    ChargeShutOffSignal(MP_C4,      3.9,    3.65) \
    ChargeShutOffSignal(Temp,       0,      1)
// clang-format on