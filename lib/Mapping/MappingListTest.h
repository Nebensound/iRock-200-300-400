/**
 * @file MappingListTest.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of Mappings of Pins to Signals for unit tests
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
    MapPin(0, AD_Charge, PinPA0) \
    MapPin(1, AD_Load, PinPA2) \
    MapPin(0, AD_Load, PinPA1) \
    MapPin(1, AD_Load, PinPA3) \
    MapPin(0, MapVar, PinPC6) \
    MapPin(0, MapVar, PinPC9) \
    MapPin(0, MapVar, PinPH0)
// clang-format on
