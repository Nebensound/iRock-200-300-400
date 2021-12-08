/**
 * @file MappingList.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of Mappings of Pins to Signals (iRock V1.1)
 *
 * Copyright (c) Nebensound GmbH 2021
 */

/*
 * A Mapping of a Pin to a Signal is defined:
 *
 *   * List          Number of the list ot add the entry to:
 *                       * 0: Base List
 *                       * 1-<MaxVariants> Variant x
 *   * Signal        The Signal the Pin will be assigned to
 *   * Pin           The Pin to assign to the Signal
 *
 * Please define here the list of all Mappings
 */
// clang-format off
#define MappingList \
    MapPin(0, AD_Shunt, PinPA0) \
    MapPin(0, MP_C1, PinPA1) \
    MapPin(0, DB06, PinPA15) \
    MapPin(0, MP_C2, PinPA2) \
    MapPin(0, MP_C3, PinPA3) \
    MapPin(0, MP_C4, PinPA4) \
    MapPin(0, AD_Load_sw, PinPA5) \
    MapPin(0, AD_Load, PinPA6) \
    MapPin(0, AD_Charge, PinPA7) \
    MapPin(0, VREF_3V, PinPB0) \
    MapPin(0, DB04, PinPB1) \
    MapPin(0, BU_C4, PinPB10) \
    MapPin(0, LED5, PinPB11) \
    MapPin(0, LED4, PinPB12) \
    MapPin(0, LED3, PinPB13) \
    MapPin(0, LED2, PinPB14) \
    MapPin(0, LED1, PinPB15) \
    MapPin(0, DB05, PinPB2) \
    MapPin(0, C_discon, PinPB3) \
    MapPin(0, L_discon, PinPB4) \
    MapPin(0, Main_Relay, PinPB5) \
    MapPin(0, Main_Relay, PinPB6) \
    MapPin(0, BU_C1, PinPB7) \
    MapPin(0, BU_C2, PinPB8) \
    MapPin(0, BU_C3, PinPB9) \
    MapPin(0, MP_Load_sw_U, PinPC0) \
    MapPin(0, MP_Load_U, PinPC1) \
    MapPin(0, L_sw_discon, PinPC10) \
    MapPin(0, DB07, PinPC13) \
    MapPin(0, MP_Batt_U, PinPC2) \
    MapPin(0, MP_Charge_U, PinPC3) \
    MapPin(0, AD_VGnd, PinPC4) \
    MapPin(0, DB03, PinPC5) \
    MapPin(0, Temp, PinPC6) \
    MapPin(0, L_discon, PinPC7) \
    MapPin(0, C_discon, PinPC8) \
    MapPin(0, L_sw_Button, PinPC9) \
    MapPin(0, DB08, PinPD2) \
    MapPin(0, DB01, PinPH0) \
    MapPin(0, AWG_Test, PinPA1) \
    MapPin(0, AWG_Test, PinPA2)
//    MapPin(0, DB02, PinPH1)
// clang-format on
