# Mapping

This module maps Pins to Signals. A Signal may have no Pins, a single Pin or multiple Pins linked. The mappings defined in this module are read-only and can not be changed at run-time except the dynamic mapping list, which is stored in the Flash memory.

## Mapping List

The assignment of Pins to a Signal is done in a mapping list. The List consists of elements with three values:

* ***List***: The number of the mapping list. Zero means the base mapping list and a number between 1 and *MaxVariants* means one of the variants.

* ***Signal***: The Signal, the Pin will be added to

* ***Pin***: The Pin which will be added to the Signal

## Base Mapping List and Variant Lists

The list zero is the base list. All mappings defined in that list are always active. The variant lists map additional Ports to Signals. Only one variant list is active at any time. There is a function to switch between the different variant mapping lists.

## Dynamic Mapping List

In addition to the base list and the variant lists there is a changeable list of additional mappings. This list is stored in the flash memory and can be changed at runtime.
