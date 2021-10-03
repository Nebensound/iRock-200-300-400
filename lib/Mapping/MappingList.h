/**
 * @file MappingList.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of Mappings of Pins to Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

/*
* A Mapping of a Pin to a Signal is defined by the SignalId and the PinId:
*
*   * List          Number of the list ot add the entry to:
*                       * 0: Base List
*                       * 1-<MaxVariants> Variant x
*
* Please define here the list of all Mappings
*/
#define MappingList \
    MapPin(0, AD_Charge, PinPA0) \
    MapPin(0, AD_Load, PinPA1)
