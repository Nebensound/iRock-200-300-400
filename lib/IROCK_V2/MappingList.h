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
/*
 * GPO_1:   PinPC13
 * GPO_2:   PinPC14
 * GPO_3:   PinPC15
 * GPO_4:   PinPH0
 * GPO_5:   PinPC6
 * GPO_6:   PinPC7
 *
 * GPI_1:   PinPB6
 * GPI_2:   PinPB7
 * GPI_3:   PinPB8
 * GPI_4:   PinPB9
 */
// clang-format off
#define MappingList \
    MapPin(0, MapVar, PinPA15) \
    MapPin(0, MapVar, PinPC10) \
    MapPin(0, MapVar, PinPC11) \
    MapPin(0, VREF_3V, PinPB0) \
    MapPin(0, AD_Charge, PinPA7) \
    MapPin(0, AD_Load, PinPC4) \
    MapPin(0, AD_Load_sw, PinPC5) \
    MapPin(0, AD_Shunt, PinPA2) \
    MapPin(0, AD_VGnd, PinPA1) \
    MapPin(0, BU_C1, PinPB12) \
    MapPin(0, BU_C2, PinPB2) \
    MapPin(0, BU_C3, PinPB1) \
    MapPin(0, BU_C4, PinPA0) \
    MapPin(0, MP_C1, PinPC0) \
    MapPin(0, MP_C2, PinPC1) \
    MapPin(0, MP_C3, PinPC2) \
    MapPin(0, MP_C4, PinPC3) \
    MapPin(0, MP_Batt_U, PinPA4) \
    MapPin(0, MP_Charge_U, PinPA3) \
    MapPin(0, MP_Load_U, PinPA5) \
    MapPin(0, MP_Load_sw_U, PinPA6) \
    MapPin(0, LED1, PinPB4) \
    MapPin(0, LED2, PinPB3) \
    MapPin(0, LED3, PinPD2) \
    MapPin(0, LED4, PinPC12) \
    MapPin(0, C_discon, PinPA8) \
    MapPin(0, L_discon, PinPC9) \
    MapPin(0, L_sw_discon, PinPC8) \
    MapPin(0, Main_Relay, PinPH1) \
    MapPin(0, Main_Relay, PinPB5) \
    MapPin(0, Temp, PinPB15) \
    \
    MapPin(1, L_On, PinPC13) \
    MapPin(1, L_sw_On, PinPC14) \
    MapPin(1, Alarm, PinPC15) \
    MapPin(1, L_discon, PinPH0) \
    MapPin(1, L_Button, PinPB6) \
    MapPin(1, L_Button, PinPB7) \
    MapPin(1, L_discon, PinPC6) \
    MapPin(1, C_discon, PinPC7) \
    \
    MapPin(2, L_On, PinPC13) \
    MapPin(2, L_sw_On, PinPC14) \
    MapPin(2, Alarm, PinPC15) \
    MapPin(2, C_discon, PinPH0) \
    MapPin(2, L_Button, PinPB6) \
    MapPin(2, L_Button, PinPB7) \
    MapPin(2, L_discon, PinPC6) \
    MapPin(2, C_discon, PinPC7) \
    \
    MapPin(3, L_On, PinPC13) \
    MapPin(3, L_sw_On, PinPC14) \
    MapPin(3, L_discon, PinPC15) \
    MapPin(3, C_discon, PinPH0) \
    MapPin(3, L_Button, PinPB6) \
    MapPin(3, L_Button, PinPB7) \
    MapPin(3, L_discon, PinPC6) \
    MapPin(3, C_discon, PinPC7) \
    \
    MapPin(4, L_On, PinPC13) \
    MapPin(4, Alarm, PinPC14) \
    MapPin(4, L_discon, PinPC15) \
    MapPin(4, C_discon, PinPH0) \
    MapPin(4, L_Button, PinPB6) \
    MapPin(4, L_discon, PinPC6) \
    MapPin(4, C_discon, PinPC7) \
    \
    MapPin(5, L_sw_On, PinPC13) \
    MapPin(5, Alarm, PinPC14) \
    MapPin(5, L_discon, PinPC15) \
    MapPin(5, C_discon, PinPH0) \
    MapPin(5, L_Button, PinPB6) \
    MapPin(5, L_discon, PinPC6) \
    MapPin(5, C_discon, PinPC7)

// clang-format on
