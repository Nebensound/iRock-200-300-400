/**
 * @file     MapPingList.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of     MapPings of Pins to Signals (iROCK V2)
 *
 * Copyright (c) Nebensound GmbH 2021
 */

/*
 * A     MapPing of a Pin to a Signal is defined:
 *
 *   * List          Number of the list ot add the entry to:
 *                       * 0: Base List
 *                       * 1-<MaxVariants> Variant x
 *   * Signal        The Signal the Pin will be assigned to
 *   * Pin           The Pin to assign to the Signal
 *
 * Please define here the list of all     MapPings
 */
// clang-format off
#define MappingList \
    MapPin(0, MapVar, PinPA15) \
    MapPin(0, MapVar, PinPC10) \
    MapPin(0, MapVar, PinPC11) \
    MapPin(0, BU_C4, PinPA0) \
    MapPin(0, AD_VGnd, PinPA1) \
    MapPin(0, AD_Shunt, PinPA2) \
    MapPin(0, MP_Charge, PinPA3) \
    MapPin(0, MP_Batt_U, PinPA4) \
    MapPin(0, MP_Load_U, PinPA5) \
    MapPin(0, MP_Load_sw_U, PinPA6) \
    MapPin(0, AD_Charge, PinPA7) \
    MapPin(0, VREF_3V, PinPB0) \
    MapPin(0, BU_C3, PinPB1) \
    MapPin(0, BU_C1, PinPB12) \
    MapPin(0, Temp, PinPB15) \
    MapPin(0, BU_C2, PinPB2) \
    MapPin(0, LED2, PinPB3) \
    MapPin(0, LED1, PinPB4) \
    MapPin(0, MP_C1, PinPC0) \
    MapPin(0, MP_C2, PinPC1) \
    MapPin(0, LED4, PinPC12) \
    MapPin(0, MP_C3, PinPC2) \
    MapPin(0, MP_C4, PinPC3) \
    MapPin(0, AD_Load, PinPC4) \
    MapPin(0, AD_Load_sw, PinPC5) \
    MapPin(0, VE_LDiscon, PinPC6) \
    MapPin(0, VE_CDiscon, PinPC7) \
    MapPin(0, GPO_Load_sw, PinPC8) \
    MapPin(0, GPO_Load, PinPC9) \
    MapPin(0, LED3, PinPD2) \
    MapPin(0, Main_Relay, PinPH1) \
    MapPin(0, Main_Relay, PinPB5) \
    MapPin(1, Main_On, PinPC13) \
    MapPin(1, Load_On, PinPC14) \
    MapPin(1, Alarm, PinPC15) \
    MapPin(1, L_discon, PinPH0) \
    MapPin(1, VE_LDiscon, PinPC6) \
    MapPin(1, VE_CDiscon, PinPC7) \
    MapPin(1, Main_Button, PinPB6) \
    MapPin(1, L_Button, PinPB7) \
    MapPin(2, Main_On, PinPC13) \
    MapPin(2, Load_On, PinPC14) \
    MapPin(2, Alarm, PinPC15) \
    MapPin(2, C_discon, PinPH0) \
    MapPin(2, VE_LDiscon, PinPC6) \
    MapPin(2, VE_CDiscon, PinPC7) \
    MapPin(2, Main_Button, PinPB6) \
    MapPin(2, L_Button, PinPB7) \
    MapPin(3, Main_On, PinPC13) \
    MapPin(3, Load_On, PinPC14) \
    MapPin(3, L_discon, PinPC15) \
    MapPin(3, C_discon, PinPH0) \
    MapPin(3, VE_LDiscon, PinPC6) \
    MapPin(3, VE_CDiscon, PinPC7) \
    MapPin(3, Main_Button, PinPB6) \
    MapPin(3, L_Button, PinPB7) \
    MapPin(4, Main_On, PinPC13) \
    MapPin(4, Alarm, PinPC14) \
    MapPin(4, L_discon, PinPC15) \
    MapPin(4, C_discon, PinPH0) \
    MapPin(4, VE_LDiscon, PinPC6) \
    MapPin(4, VE_CDiscon, PinPC7) \
    MapPin(4, Main_Button, PinPB6) \
    MapPin(5, Load_On, PinPC13) \
    MapPin(5, Alarm, PinPC14) \
    MapPin(5, L_discon, PinPC15) \
    MapPin(5, C_discon, PinPH0) \
    MapPin(5, VE_LDiscon, PinPC6) \
    MapPin(5, VE_CDiscon, PinPC7) \
    MapPin(5, L_Button, PinPB6)

// clang-format on
