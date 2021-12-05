/**
 * @file PinList.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Pins for iRock V2 hardware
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
// clang-format off
#define PinList \
    Pin(PinPA0, PA0, DigitalOutputPin, 0.0, 0.0, false, false, "BU Cell 4") \
    Pin(PinPA1, PA1, AnalogInputPin, 0.0, 0.0, false, false, "Virtual Ground") \
    Pin(PinPA2, PA2, AnalogInputPin, 180.0, -1.5, false, false, "Shunt") \
    Pin(PinPA3, PA3, AnalogInputPin, 7.0, 0.0, false, false, "Charge voltage") \
    Pin(PinPA4, PA4, AnalogInputPin, 7.0, 0.0, false, false, "Battery voltage") \
    Pin(PinPA5, PA5, AnalogInputPin, 7.0, 0.0, false, false, "Load voltage") \
    Pin(PinPA6, PA6, AnalogInputPin, 7.0, 0.0, false, false, "Load switched voltage") \
    Pin(PinPA7, PA7, AnalogInputPin, 0.1, 0.0, false, false, "Charge Shunt") \
    Pin(PinPA8, PA8, DigitalOutputPin, 0.0, 0.0, false, false, "GPO Charge") \
    Pin(PinPA15, PA15, DigitalInputPullUpPin, 0.0, 0.0, true, false, "Dip switch 1") \
    Pin(PinPB0, PB0, VrefIntExternPin, 0.0, 0.0, false, false, "Vref-Int Extern") \
    Pin(PinPB1, PB1, DigitalOutputPin, 0.0, 0.0, false, false, "BU Cell 3") \
    Pin(PinPB2, PB2, DigitalOutputPin, 0.0, 0.0, false, false, "BU Cell 2") \
    Pin(PinPB3, PB3, DigitalOutputPin, 0.0, 0.0, false, false, "LED 2") \
    Pin(PinPB4, PB4, DigitalOutputPin, 0.0, 0.0, false, false, "LED 1") \
    Pin(PinPB5, PB5, DigitalOutputPin, 0.0, 0.0, false, false, "Main Relay Off") \
    Pin(PinPB6, PB6, DigitalInputPullUpPin, 0.0, 0.0, true, false, "GPI 1") \
    Pin(PinPB7, PB7, DigitalInputPullUpPin, 0.0, 0.0, true, false, "GPI 2") \
    Pin(PinPB8, PB8, DigitalInputPullUpPin, 0.0, 0.0, true, false, "GPI 3") \
    Pin(PinPB9, PB9, DigitalInputPullUpPin, 0.0, 0.0, true, false, "GPI 4") \
    Pin(PinPB12, PB12, DigitalOutputPin, 0.0, 0.0, false, false, "BU Cell 1") \
    Pin(PinPB15, PB15, DigitalInputPullDownPin, 0.0, 0.0, false, false, "Temperature switch") \
    Pin(PinPC0, PC0, AnalogInputPin, 2.0, 0.0, false, false, "Cell 1 voltage") \
    Pin(PinPC1, PC1, AnalogInputPin, 2.0, 0.0, false, false, "Cell 2 voltage") \
    Pin(PinPC2, PC2, AnalogInputPin, 2.0, 0.0, false, false, "Cell 3 voltage") \
    Pin(PinPC3, PC3, AnalogInputPin, 2.0, 0.0, false, false, "Cell 4 voltage") \
    Pin(PinPC4, PC4, AnalogInputPin, 0.1, 0.0, false, false, "Load Shunt") \
    Pin(PinPC5, PC5, AnalogInputPin, 0.1, 0.0, false, false, "Load switched Shunt") \
    Pin(PinPC6, PC6, DigitalOutputPin, 0.0, 0.0, false, false, "GPO 5") \
    Pin(PinPC7, PC7, DigitalOutputPin, 0.0, 0.0, false, false, "GPO 6") \
    Pin(PinPC8, PC8, DigitalOutputPin, 0.0, 0.0, false, false, "GPO Load switched") \
    Pin(PinPC9, PC9, DigitalOutputPin, 0.0, 0.0, false, false, "GPO Load") \
    Pin(PinPC10, PC10, DigitalInputPullUpPin, 0.0, 0.0, true, false, "Dip switch 2") \
    Pin(PinPC11, PC11, DigitalInputPullUpPin, 0.0, 0.0, true, false, "Dip switch 3") \
    Pin(PinPC12, PC12, DigitalOutputPin, 0.0, 0.0, false, false, "LED 4") \
    Pin(PinPC13, PC13, DigitalOutputOpenDrainPin, 0.0, 0.0, false, true, "GPO 1") \
    Pin(PinPC14, PC14, DigitalOutputOpenDrainPin, 0.0, 0.0, false, true, "GPO 2") \
    Pin(PinPC15, PC15, DigitalOutputOpenDrainPin, 0.0, 0.0, false, true, "GPO 3") \
    Pin(PinPD2, PD2, DigitalOutputPin, 0.0, 0.0, false, false, "LED 3") \
    Pin(PinPH0, PH0, DigitalOutputOpenDrainPin, 0.0, 0.0, false, true, "GPO 4") \
    Pin(PinPH1, PH1, DigitalOutputPin, 0.0, 0.0, false, false, "Main Relay On")
// clang-format on
