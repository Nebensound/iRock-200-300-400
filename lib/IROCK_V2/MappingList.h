/**
 * @file MappingList.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of Mappings of Pins to Signals (iROCK V2)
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
#define MappingList                                                                                                                                       \
    MapPin(0, MapVar, PinPA15)                                                                                                                            \
        MapPin(0, MapVar, PinPC10)                                                                                                                        \
            MapPin(0, MapVar, PinPC11)                                                                                                                    \
                MapPin(0, BU_C4, PinPA0)                                                                                                                  \
                    MapPin(0, AD_VGnd, PinPA1)                                                                                                            \
                        MapPin(0, AD_Shunt, PinPA2)                                                                                                       \
                            MapPin(0, MP_Charge, PinPA3)                                                                                                  \
                                MapPin(0, MP_Batt_U, PinPA4)                                                                                              \
                                    MapPin(0, MP_Load_U, PinPA5)                                                                                          \
                                        MapPin(0, MP_Load_sw_U, PinPA6)                                                                                   \
                                            MapPin(0, AD_Charge, PinPA7)                                                                                  \
                                                MapPin(0, VREF_3V, PinPB0)                                                                                \
                                                    MapPin(0, BU_C3, PinPB1)                                                                              \
                                                        MapPin(0, BU_C1, PinPB12)                                                                         \
                                                            MapPin(0, Temp, PinPB15)                                                                      \
                                                                MapPin(0, BU_C2, PinPB2)                                                                  \
                                                                    MapPin(0, LED2, PinPB3)                                                               \
                                                                        MapPin(0, LED1, PinPB4)                                                           \
                                                                            MapPin(0, MP_C1, PinPC0)                                                      \
                                                                                MapPin(0, MP_C2, PinPC1)                                                  \
                                                                                    MapPin(0, LED4, PinPC12)                                              \
                                                                                        MapPin(0, MP_C3, PinPC2)                                          \
                                                                                            MapPin(0, MP_C4, PinPC3)                                      \
                                                                                                MapPin(0, AD_Load, PinPC4)                                \
                                                                                                    MapPin(0, AD_Load_sw, PinPC5)                         \
                                                                                                        MapPin(0, VE_LDiscon, PinPC6)                     \
                                                                                                            MapPin(0, VE_CDiscon, PinPC7)                 \
                                                                                                                MapPin(0, GPO_Load_sw, PinPC8)            \
                                                                                                                    MapPin(0, GPO_Load, PinPC9)           \
                                                                                                                        MapPin(0, LED3, PinPD2)           \
                                                                                                                            MapPin(0, Main_Relay, PinPH1) \
                                                                                                                                MapPin(0, Main_Relay, PinPB5)
