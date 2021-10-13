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
*   * Gain          Factor to multiply the Analog Value with
*	* Offset        Offset to add to the Analog Value
*	* Precision     Number of Digit to interpret as after the decimal point
*                   for Gain and Offset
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
#define PinList                                                                                                                                                                                                                                  \
    Pin(PinATEMP, ATEMP, AnalogInputPin, 0, 0, 0, false, false, "ATEMP CPU-Temperature")                                                                                                                                                         \
        Pin(PinAVREF, AVREF, AnalogInputPin, 0, 0, 0, false, false, "AVREF Vref-Int")                                                                                                                                                            \
            Pin(PinPA0, PA0, DigitalOutputPin, 0, 0, 0, false, false, "PA0")                                                                                                                                                                     \
                Pin(PinPA1, PA1, AnalogInputPin, 0, 0, 0, false, false, "PA1")                                                                                                                                                                   \
                    Pin(PinPA2, PA2, AnalogInputPin, 2000, 15, 10, false, false, "PA2")                                                                                                                                                          \
                        Pin(PinPA3, PA3, AnalogInputPin, 1000000 / 7, 0, 6, false, false, "PA3")                                                                                                                                                 \
                            Pin(PinPA4, PA4, AnalogInputPin, 1000000 / 7, 0, 6, false, false, "PA4")                                                                                                                                             \
                                Pin(PinPA5, PA5, AnalogInputPin, 1000000 / 7, 0, 6, false, false, "PA5")                                                                                                                                         \
                                    Pin(PinPA6, PA6, AnalogInputPin, 1000000 / 7, 0, 6, false, false, "PA6")                                                                                                                                     \
                                        Pin(PinPA7, PA7, AnalogInputPin, 10, 0, 0, false, false, "PA7")                                                                                                                                          \
                                            Pin(PinPA8, PA8, DigitalOutputPin, 0, 0, 0, false, false, "PA8")                                                                                                                                     \
                                                Pin(PinPA15, PA15, DigitalInputPullUpPin, 0, 0, 0, false, false, "PA15")                                                                                                                         \
                                                    Pin(PinPB0, PB0, VrefIntExternPin, 0, 0, 0, false, false, "PB0 Vref-Int Extern")                                                                                                             \
                                                        Pin(PinPB1, PB1, DigitalOutputPin, 0, 0, 0, false, false, "PB1")                                                                                                                         \
                                                            Pin(PinPB2, PB2, DigitalOutputPin, 0, 0, 0, false, false, "PB2")                                                                                                                     \
                                                                Pin(PinPB3, PB3, DigitalOutputPin, 0, 0, 0, false, false, "PB3")                                                                                                                 \
                                                                    Pin(PinPB4, PB4, DigitalOutputPin, 0, 0, 0, false, false, "PB4")                                                                                                             \
                                                                        Pin(PinPB5, PB5, DigitalOutputPin, 0, 0, 0, false, false, "PB5")                                                                                                         \
                                                                            Pin(PinPB6, PB6, DigitalInputPullUpPin, 0, 0, 0, true, false, "PB6")                                                                                                 \
                                                                                Pin(PinPB7, PB7, DigitalInputPullUpPin, 0, 0, 0, true, false, "PB7")                                                                                             \
                                                                                    Pin(PinPB8, PB8, DigitalInputPin, 0, 0, 0, false, false, "PB8")                                                                                              \
                                                                                        Pin(PinPB9, PB9, DigitalInputPin, 0, 0, 0, false, false, "PB9")                                                                                          \
                                                                                            Pin(PinPB12, PB12, DigitalOutputPin, 0, 0, 0, false, false, "PB12")                                                                                  \
                                                                                                Pin(PinPB15, PB15, DigitalInputPullDownPin, 0, 0, 0, false, false, "PB15")                                                                       \
                                                                                                    Pin(PinPC0, PC0, AnalogInputPin, 10 / 2, 0, 1, false, false, "PC0")                                                                          \
                                                                                                        Pin(PinPC1, PC1, AnalogInputPin, 10 / 2, 0, 1, false, false, "PC1")                                                                      \
                                                                                                            Pin(PinPC2, PC2, AnalogInputPin, 10 / 2, 0, 1, false, false, "PC2")                                                                  \
                                                                                                                Pin(PinPC3, PC3, AnalogInputPin, 10 / 2, 0, 1, false, false, "PC3")                                                              \
                                                                                                                    Pin(PinPC4, PC4, AnalogInputPin, 10, 0, 0, false, false, "PC4")                                                              \
                                                                                                                        Pin(PinPC5, PC5, AnalogInputPin, 10, 0, 0, false, false, "PC5")                                                          \
                                                                                                                            Pin(PinPC6, PC6, DigitalOutputPin, 0, 0, 0, false, false, "PC6")                                                     \
                                                                                                                                Pin(PinPC7, PC7, DigitalOutputPin, 0, 0, 0, false, false, "PC7")                                                 \
                                                                                                                                    Pin(PinPC8, PC8, DigitalOutputPin, 0, 0, 0, false, false, "PC8")                                             \
                                                                                                                                        Pin(PinPC9, PC9, DigitalOutputPin, 0, 0, 0, false, false, "PC9")                                         \
                                                                                                                                            Pin(PinPC10, PC10, DigitalInputPullUpPin, 0, 0, 0, false, false, "PC10")                             \
                                                                                                                                                Pin(PinPC11, PC11, DigitalInputPullUpPin, 0, 0, 0, false, false, "PC11")                         \
                                                                                                                                                    Pin(PinPC12, PC12, DigitalOutputPin, 0, 0, 0, false, false, "PC12")                          \
                                                                                                                                                        Pin(PinPC13, PC13, DigitalOutputOpenDrainPin, 0, 0, 0, false, true, "PC13")              \
                                                                                                                                                            Pin(PinPC14, PC14, DigitalOutputOpenDrainPin, 0, 0, 0, false, true, "PC14")          \
                                                                                                                                                                Pin(PinPC15, PC15, DigitalOutputOpenDrainPin, 0, 0, 0, false, true, "PC15")      \
                                                                                                                                                                    Pin(PinPD2, PD2, DigitalOutputPin, 0, 0, 0, false, false, "PD2")             \
                                                                                                                                                                        Pin(PinPH0, PH0, DigitalOutputOpenDrainPin, 0, 0, 0, false, true, "PH0") \
                                                                                                                                                                            Pin(PinPH1, PH1, DigitalOutputPin, 0, 0, 0, false, false, "PH1")
