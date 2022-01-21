/**
 * @file LoadShutOffSignals.h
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
 * @param Min if the value of the signal is smaller than Min load shut off will trigger
 * @param Min_Release if the value of the signal is bigger than Release load shut off will return to default
 * @param Max if the value of the signal is smaller than Min load shut off will trigger
 * @param Max_Release if the value of the signal is bigger than Release load shut off will return to default
 */
// clang-format off
//                    ID            Mode        Min     Min_Release Max     Max_Release
#define LoadShutOffSignalList \
    LoadShutOffSignal(AD_Shunt,     MinCompare, -200.0, -160.0,     0,      0) \
    LoadShutOffSignal(AD_Load_sw,   MinCompare, -55.0,  -45.0,      0,      0) \
    LoadShutOffSignal(MP_C1,        MinCompare, 2.8,    3.2,        0,      0) \
    LoadShutOffSignal(MP_C2,        MinCompare, 2.8,    3.2,        0,      0) \
    LoadShutOffSignal(MP_C3,        MinCompare, 2.8,    3.2,        0,      0) \
    LoadShutOffSignal(MP_C4,        MinCompare, 2.8,    3.2,        0,      0) \
    LoadShutOffSignal(Temp_L,       MaxCompare, 0,      0,          100,    90)
#define LoadShutOffSwSignalList \
    LoadShutOffSwSignal(AD_Shunt,   MinCompare, -180.0, -160.0,     0,      0) \
    LoadShutOffSwSignal(AD_Load_sw, MinCompare, -50.0,  -40.0,      0,      0) \
    LoadShutOffSwSignal(MP_C1,      MinCompare, 2.9,    3.3,        0,      0) \
    LoadShutOffSwSignal(MP_C2,      MinCompare, 2.9,    3.3,        0,      0) \
    LoadShutOffSwSignal(MP_C3,      MinCompare, 2.9,    3.3,        0,      0) \
    LoadShutOffSwSignal(MP_C4,      MinCompare, 2.9,    3.3,        0,      0) \
    LoadShutOffSwSignal(Temp_L_sw,  MaxCompare, 0,      0,          100,    90)
// clang-format on