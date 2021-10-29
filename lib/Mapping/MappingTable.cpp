/**
 * @file MappingTable.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Table of all Mappings of Pins to Signals
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#include <MappingTable.h>

const MappingTableRecord MappingTable[] = {MappingList};
const unsigned int NoOfAllMappings = sizeof(MappingTable) / sizeof(MappingTableRecord);
#undef AddPin
