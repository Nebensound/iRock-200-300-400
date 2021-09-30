# Signals

This module defines all known Signals in the system and offers a set of functions on them.

> ## Note
>
> **The Signal list is read-only** and can not be changed at run-time!

## Attributes of a Signal

A Signal consists of the following attributes:

* ***Name***: The name of the Signal. It will become a enum value of the type SignalId. The SignalId can also be requested as a string. Please note that the maximal number of characters for a SignalId (please see section SignalId) is defined in the SignalTable.h as SignalTableIdLength.

* ***Type***: There are different types of Signals supported (please see section SignalType).

* ***Unit***: This is a string representing the Unit of the Signal values. Please note that the maximal number of characters for the Unit string is defined in the SignalTable.h as SignalTableUnitLength.

* ***Description***: This is a string describing the Signal. Please note that the maximal number of characters for the Description string is defined in the SignalTable.h as SignalTableDescriptionLength.

* ***Gain***: This is the scaling factor for the Signal (please see section Scaling of Signal Values).

* ***Offset***: This is the scaling Offset for the  Signal (please see section Scaling of Signal Values).

* ***Precision***: This is the scaling Precision for the Signal (please see section Scaling of Signal Values).

* ***InitValue***: This is the initial value an Output Signal will become at reset. For Digital Signals the value 0 represents false, and all other values are interpreted as true. For Input Signals the attribute is ignored and should be set to 0, Except for the *SignalType* *Button* where it allows to define the initial state of the "switch".

* ***Calibration***: A boolean attribute defining if the Signal allows/needs calibration. Only Analog Input Signals allow calibration. For other Signals the attribute is ignored and should be set to false.

* ***Generic***: This boolean attribute defines if a Signal is a Generic Signal and allows Pins to be added to it at run-time. Only Output Signals allow dynamic addition of Pins at run-time. For other Signals the attribute is ignored and should be set to false.

## *SignalId*

Each defined Signal has a unique name called *SignalId*. During the definition all names are added to an enum type *SignalId*. The module adds a special value to the enum *SignalId* which is:

* ***NoSignal***: This *SignalId* represents a not existing Signal and is returned by functions which return a *SignalId* if there is no Signal found or an other error has happened.

> ## Warning
>
> **The *SignalId* *NoSignal* represents a positive number and not 0**. This means a check like:
>
>> `if (SignalIdX) return "NoSignal";` **<-- Does not work!**
>
> Please use instead:
>
>> `if (SignalIdX == NoSignal) return "NoSignal";` **<-- Works!**

## *SignalType*

Signals support multiple types of Signals. Depending on the *SignalType* which is an enum representing the different types different functionalities are supported:

* ***NotASignal***: This SignalType represents a not existing *SignalType* and is returned by functions which return a *SignalType* if there is no Signal or *SignalType* found or an other error has happened.

* ***AnalogInput***: This is an Analog Input Signal which allows to read analog values. Values are scaled automatically with the defined scale if defined.

* ***AnalogOutput***: This is an Analog Output Signal which allows to set analog values. Values are scaled automatically with the defined scale if defined.

* ***DifferentialInput***: This is a variant of the *AnalogInput*. It consists of two Analog Input Pins where the Signal is the difference of both values.

* ***DigitalInput***: This is a Digital Input Signal which allows to read digital values.

* ***DigitalOutput***: This is a Digital Output Signal which allows to set digital values.

* ***Switch***: This is a Switch Input Signal which allows to read the value of a switch.

* ***Button***: This is a Button Input Signal which allows to read the value of a button. It provides also the status of a toggled value which can be switched on and off with the button.

## Scaling of Signal Values

AnalogSignals like Analog Pins can be scaled. Scaling means that the read value or the value set will be converted into an "raw" value which is then be used with the Pin to get/set the Pin.

The conversion is using three parameters:

* ***Gain***: Gain is the factor the Signal value is multiplied with.

* ***Offset***: Offset is added to the Signal value.

* ***Precision***: Specifies how many digits *Gain* and *Offset* have to allow to define precise parameters with a defined number of digits.

> ## Tip
>
> If you do not want any scaling to happen use the following values:
>
> * *Gain* = 0
> * *Offset* = 0
> * *Precision* = 0

An example of an Analog Input Signal makes the scaling easier to understand:

* Input
  * Signal Value: 4711
  * Gain: 5
  * Offset: -7110
  * Precision: 1

* Calculation
  * Gain -> 0.5
  * Offset -> -711
  * "raw" -> (4711 + Offset) x Gain
          -> (4711 + -711) x 0.5
          -> 4000 x 0.5
          -> 2000

* Output
  * "raw" value: 2000

In the case of an Input the calculation is exactly as above shown. In case of an Output the calculation is different as the following sample shows:

* Input
  * "raw": 2000
  * Gain: 5
  * Offset: -7110
  * Precision: 1

* Calculation
  * Gain -> 0.5
  * Offset -> -711
  * Signal Value -> (2000 / Gain) - Offset
                 -> (2000 / 0.5) - -711
                 -> 4000 + 711
                 -> 4711

* Output
  * Signal Value: 4711

This way the scaling allows to use the same parameters to scale Input and for Output Signals in a consistent way.
