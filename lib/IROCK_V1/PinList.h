/**
 * @file PinList.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Pins for iRock V1 hardware
 *
 * Copyright (c) Nebensound GmbH 2021
 */

/*
* A Pin is defined by the following parameters:
*
*	* PinId	        Id of the Pin an enum (e.g. PinPA1) which is the index
*					into the Pin table
*   * PinNo         The number of the Pin on the Processor a symbolic constant
*                   of the used hardware board (e.g. PA1)
*	* Type			Type of the Pin. One of the following values:
*						* AnalogInputPin
*                       * AnalogOutputPin
*	                    * DigitalInputPin
*	                    * DigitalInputPullUpPin
*	                    * DigitalInputPullDownPin
*	                    * DigitalOutputPin
*                       * DigitalOutputOpenDrainPin
*	                    * VrefIntExternPin
*   * Gain          Factor (float) to multiply the Analog Value with
*	* Offset        Offset (float) to add to the Analog Value
*   * Smooth        This factor defines the smoothing of the average values:
*                       * Lesser values = stronger smoothing
*                       * Higher values less smoothing
*	* Inverted		Boolean defining if the Digital Value should be inverted
*	* Generic  	    This boolean attribute defines if the Pin is a Generic
*                   Pin and allows to be added to a Signal at run-time.
*                   Only Output Pins allow dynamic addition at run-time.
*                   For other Pins the attribute is ignored and should
*                   be set to false.
*	* Description 	Description of the Pin
*
*
* Please define here the list of all Pins
*/
#define PinList \
    Pin(PinAVREF,AVREF, AnalogInputPin, 0.0, 0.0, false, false, "AVREF Vref-Int") \
    Pin(PinPA0, PA0, AnalogInputPin, 0.0, 0.0, false, false, "PA0") \
    Pin(PinPA1, PA1, AnalogInputPin, 0.0, 0.0, false, false, "PA1") \
    Pin(PinPA2, PA2, AnalogInputPin, 0.0, 0.0, false, false, "PA2") \
    Pin(PinPA3, PA3, AnalogInputPin, 0.0, 0.0, false, false, "PA3") \
    Pin(PinPA4, PA4, AnalogInputPin, 0.0, 0.0, false, false, "PA4") \
    Pin(PinPA5, PA5, AnalogInputPin, 0.0, 0.0, false, false, "PA5") \
    Pin(PinPA6, PA6, AnalogInputPin, 0.0, 0.0, false, false, "PA6") \
    Pin(PinPA7, PA7, AnalogInputPin, 0.0, 0.0, false, false, "PA7") \
    Pin(PinPB0, PB0, VrefIntExternPin, 0.0, 0.0, false, false, "PB0 Vref-Int Extern") \
    Pin(PinPB11, PB11, DigitalOutputPin, 0.0, 0.0, false, false, "PB11") \
    Pin(PinPB12, PB12, DigitalOutputPin, 0.0, 0.0, false, false, "PB12") \
    Pin(PinPB13, PB13, DigitalOutputPin, 0.0, 0.0, false, false, "PB13") \
    Pin(PinPB14, PB14, DigitalOutputPin, 0.0, 0.0, false, false, "PB14") \
    Pin(PinPB15, PB15, DigitalOutputPin, 0.0, 0.0, false, false, "PB15") \
    Pin(PinPC4, PC4, AnalogInputPin, 0.0, 0.0, false, false, "PC4")
