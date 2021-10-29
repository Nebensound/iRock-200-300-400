# Pins

This module defines all Pins of the system and offers a set of functions on them.

> ## Note
>
> **The Pin list is read-only** and can not be changed at run-time!

## Attributes of a Pin

A Pin consists of the following attributes:

* ***Name***: The name of the Pin. It will become a enum value of the type *PinId*. The *PinId* can also be requested as a string. Please note that the maximal number of characters for a *PinId* (please see section PinId) is defined in the PinTable.h as PinTableIdLength.

* ***PinNo***: The number of the Pin on the Processor as a symbolic constant of the used hardware board (e.g. PA1).

* ***Type***: There are different types of Pins supported (please see section PinType).

* ***Description***: This is a string describing the Pin. Please note that the maximal number of characters for the Description string is defined in the PinTable.h as PinTableDescriptionLength.

* ***Gain***: This is the scaling factor for the Pin (please see section Scaling of Pin Values).

* ***Offset***: This is the scaling Offset for the Pin (please see section Scaling of Pin Values).

* ***Smooth***: This factor defines the smoothing of the average values (lesser values stronger smoothing - higher values less smoothing).

* ***Inverted***: Defining if a Digital Pin is inverted or not.

* ***Generic***: This boolean attribute defines if a Pin is a Generic Pin and can be added to a Signal at run-time. Only Output Pins can be dynamically added to Signals at run-time. For other Pins the attribute is ignored and should be set to false.

## *PinId*

Each defined Pin has a unique name called *PinId*. During the definition all names are added to an enum type *PinId*. The module adds a special value to the enum *PinId* which is:

* ***NoPin***: This *PinId* represents a not existing Pin and is returned by functions which return a *PinId* if there is no Pin found or an other error has happened.

> ## Warning
>
> **The *PinId* *NoPin* represents a positive number and not 0**. This means a check like:
>
>> `if (PinIdX) return "NoPin";` **<-- Does not work!**
>
> Please use instead:
>
>> `if (PinIdX == NoPin) return "NoPin";` **<-- Works!**

## *PinType*

Pins support multiple types of Pins. Depending on the *PinType* which is an enum representing the different types different functionalities are supported:

* ***NotAPin***: This PinType represents a not existing *PinType* and is returned by functions which return a *PinType* if there is no Pin or *PinType* found or an other error has happened.

* ***AnalogInputPin***: This is an Analog Input Pin which allows to read analog values. Values are scaled automatically with the defined scale if defined.

* ***AnalogOutputPin***: This is an Analog Output Pin which allows to set analog values. Values are scaled automatically with the defined scale if defined.

* ***DigitalInputPin***: This is a Digital Input Pin which allows to read digital values.

* ***DigitalInputPullUpPin***: This is a Digital Input Pin with Pull-Up which allows to read digital values.

* ***DigitalInputPullUpPin***: This is a Digital Input Pin with Pull-Up which allows to read digital values.

* ***DigitalInputPullDownPin***: This is a Digital Input Pin with Pull-Down which allows to read digital values.

* ***DigitalOutputPin***: This is a Digital Output Pin which allows to set digital values.

* ***DigitalOutputOpenDrainPin***: This is an Open Drain Digital Output Pin which allows to set digital values.

* ***VrefIntExternPin***: This is a special Pin type which defines this Pin to Output the internal Reference voltage. This can only be defined for particular Pins please check the documentation of your processor. No value can be set or read for a Pin of that type.

## Scaling of Pin Values

Analog Pins can be scaled. Scaling means that the "raw" value read or the value set will be converted into or from a scaled value which is visible to the application. The value visible to the application is a float value. There are also functions to read and set the "raw" values.

The conversion is using two parameters:

* ***Gain***: Gain is the factor the Pin value is multiplied with.

* ***Offset***: Offset is added to the Pin value.

> ## Tip
>
> If you do not want any scaling to happen use the following values:
>
> * *Gain* = 0.0
> * *Offset* = 0.0

An example of an Analog Input Pin makes the scaling easier to understand:

* Input
  * Pin Value: 4711
  * Gain: 0.5
  * Offset: -711.0

* Calculation
  * Gain -> 0.5
  * Offset -> -711.0
  * -> (4711 + Offset) x Gain
    -> (4711 + -711.0) x 0.5
    -> 4000.0 x 0.5
    -> 2000.0

* Output
  * value: 2000.0

In the case of an Input the calculation is exactly as above shown. In case of an Output the calculation is different as the following sample shows:

* Input
  * Value: 2000.0
  * Gain: 0.5
  * Offset: -711.0

* Calculation
  * Gain -> 0.5
  * Offset -> -711.0
  * -> (2000.0 / Gain) - Offset
    -> (2000.0 / 0.5) - -711.0
    -> 4000.0 + 711.0
    -> 4711

* Output
  * "raw" value: 4711

This way the scaling allows to use the same parameters to scale Input and Output Pins in a consistent way.
