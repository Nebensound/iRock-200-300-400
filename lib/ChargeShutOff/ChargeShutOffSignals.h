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
 * @param Mode  0 = no comparison
 *              1 = min
 *              2 = max
 *              3 = min and max
 * @param Max if the value of the signal is bigger than Max charge shut off will trigger
 * @param Release if the value of the signal is smaller than Release charge shut off will return to default
 */
// clang-format off
//                      ID          Mode        Min     Min_Release Max     Max_Release
#define ChargeShutOffSignalList \
    ChargeShutOffSignal(AD_Charge,  MaxCompare, 0,      0,          200,    160) \
    ChargeShutOffSignal(AD_Shunt,   MaxCompare, 0,      0,          200,    160) \
    ChargeShutOffSignal(MP_C1,      MaxCompare, 0,      0,          3.9,    3.65) \
    ChargeShutOffSignal(MP_C2,      MaxCompare, 0,      0,          3.9,    3.65) \
    ChargeShutOffSignal(MP_C3,      MaxCompare, 0,      0,          3.9,    3.65) \
    ChargeShutOffSignal(MP_C4,      MaxCompare, 0,      0,          3.9,    3.65) \
    ChargeShutOffSignal(Temp,       MaxCompare, 0,      0,          0,      1) \
    ChargeShutOffSignal(Temp_C,     MaxCompare, 0,      0,          100,    90)
// clang-format on
