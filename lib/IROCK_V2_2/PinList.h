/**
 * @file PinList.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Definition of all Pins for iRock V2_2 hardware
 *
 * Copyright (c) Nebensound GmbH 2021
 */

/*
 * A Pin is defined by the following parameters:
 *
 *	* PinId	        Id of the Pin an enum (e.g. PinPA1) which is the index
 *					into the Pin table
 *  * PinNo         The number of the Pin on the Processor a symbolic constant
 *                   of the used hardware board (e.g. PA1)
 *	* Type			Type of the Pin. One of the following values:
 *						* AnalogInputPin
 *                      * AnalogOutputPin
 *	                    * DigitalInputPin
 *	                    * DigitalInputPullUpPin
 *	                    * DigitalInputPullDownPin
 *	                    * DigitalOutputPin
 *                      * DigitalOutputOpenDrainPin
 *	                    * VrefIntExternPin
 *  * Gain          Factor (float) to multiply the Analog Value with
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
//      PinName             Pin/Address PinType                     Gain    Offset  Invert  Generic Description
#define PinList \
    Pin(PinDip1,            PA15,       DigitalInputPullUpPin,      1.0,    0.0,    true,   false,  "Dip switch 1") \
    Pin(PinDip3,            PC11,       DigitalInputPullUpPin,      1.0,    0.0,    true,   false,  "Dip switch 3") \
    Pin(PinDip2,            PC10,       DigitalInputPullUpPin,      1.0,    0.0,    true,   false,  "Dip switch 2") \
    Pin(PinAD_Charge,       PA7,        AnalogInputPin,             0.1,    0.0,    false,  false,  "Charge Shunt") \
    Pin(PinAD_Load,         PC4,        AnalogInputPin,             0.1,    0.0,    false,  false,  "Load Shunt") \
    Pin(PinAD_Load_sw,      PC5,        AnalogInputPin,             0.1,    0.0,    false,  false,  "Load switched Shunt") \
    Pin(PinShunt,           PA2,        AnalogInputPin,             1.0,    0.0,    false,  false,  "Shunt") \
    Pin(PinV_GND,           PA1,        AnalogInputPin,             1.0,    0.0,    false,  false,  "Virtual Ground") \
    Pin(PinBU_C1,           PB12,       DigitalOutputPin,           1.0,    0.0,    false,  false,  "BU Cell 1") \
    Pin(PinBU_C2,           PB2,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "BU Cell 2") \
    Pin(PinBU_C3,           PB1,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "BU Cell 3") \
    Pin(PinBU_C4,           PA0,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "BU Cell 4") \
    Pin(PinMP_C1,           PC0,        AnalogInputPin,             2.0,    0.0,    false,  false,  "Cell 1 voltage") \
    Pin(PinMP_C2,           PC1,        AnalogInputPin,             2.0,    0.0,    false,  false,  "Cell 2 voltage") \
    Pin(PinMP_C3,           PC2,        AnalogInputPin,             2.0,    0.0,    false,  false,  "Cell 3 voltage") \
    Pin(PinMP_C4,           PC3,        AnalogInputPin,             2.0,    0.0,    false,  false,  "Cell 4 voltage") \
    Pin(PinMP_Batt_U,       PA4,        AnalogInputPin,             7.0,    0.0,    false,  false,  "Battery voltage") \
    Pin(PinMP_Charge_U,     PA3,        AnalogInputPin,             7.0,    0.0,    false,  false,  "Charge voltage") \
    Pin(PinMP_Load_U,       PA5,        AnalogInputPin,             7.0,    0.0,    false,  false,  "Load voltage") \
    Pin(PinMP_Load_sw_U,    PA6,        AnalogInputPin,             7.0,    0.0,    false,  false,  "Load switched voltage") \
    Pin(PinLED1,            PB4,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "LED 1") \
    Pin(PinLED2,            PB3,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "LED 2") \
    Pin(PinLED3,            PD2,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "LED 3") \
    Pin(PinC_discon,        PA8,        DigitalOutputPin,           1.0,    0.0,    true,   false,  "GPO Charge") \
    Pin(PinL_discon,        PC9,        DigitalOutputPin,           1.0,    0.0,    true,   false,  "GPO Load") \
    Pin(PinL_sw_discon,     PC8,        DigitalOutputPin,           1.0,    0.0,    true,   false,  "GPO Load switched") \
    Pin(PinMain_Relay_On,   PH1,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "Main Relay On") \
    Pin(PinMain_Relay_Off,  PB5,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "Main Relay Off") \
    Pin(PinTemp,            PB15,       DigitalInputPullDownPin,    1.0,    0.0,    false,  false,  "Temperature switch") \
    Pin(PinTemp_C,          0b1001000,  I2CTempPin,                 0.5,    0.0,    false,  false,  "Temperature sensor Charge") \
    Pin(PinTemp_L,          0b1001001,  I2CTempPin,                 0.5,    0.0,    false,  false,  "Temperature sensor Load") \
    Pin(PinTemp_L_sw,       0b1001010,  I2CTempPin,                 0.5,    0.0,    false,  false,  "Temperature sensor sw Load") \
    Pin(PinGPI_1,           PB6,        DigitalInputPullUpPin,      1.0,    0.0,    true,   false,  "GPI 1") \
    Pin(PinGPI_2,           PB7,        DigitalInputPullUpPin,      1.0,    0.0,    true,   false,  "GPI 2") \
    Pin(PinGPI_3,           PC12,       DigitalInputPullUpPin,      1.0,    0.0,    true,   false,  "GPI 3") \
    Pin(PinGPI_4,           PB0,        DigitalInputPullUpPin,      1.0,    0.0,    true,   false,  "GPI 4") \
    Pin(PinGPO_1,           PC13,       DigitalOutputOpenDrainPin,  1.0,    0.0,    true,   true,   "GPO 1") \
    Pin(PinGPO_2,           PC14,       DigitalOutputOpenDrainPin,  1.0,    0.0,    true,   true,   "GPO 2") \
    Pin(PinGPO_3,           PC15,       DigitalOutputOpenDrainPin,  1.0,    0.0,    true,   true,   "GPO 3") \
    Pin(PinGPO_4,           PH0,        DigitalOutputOpenDrainPin,  1.0,    0.0,    true,   true,   "GPO 4") \
    Pin(PinGPO_5,           PC6,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "GPO 5") \
    Pin(PinGPO_6,           PC7,        DigitalOutputPin,           1.0,    0.0,    false,  false,  "GPO 6") \
    Pin(PinModBusPV,        PB13,       DigitalOutputPin,           1.0,    0.0,    false,  false,  "ADM2483 PV Pin") \
    Pin(PinModBusTxD,       PB10,       DigitalOutputPin,           1.0,    0.0,    false,  false,  "ADM2483 TxD Pin") \
    Pin(PinModBusRxD,       PB11,       DigitalInputPin,            1.0,    0.0,    false,  false,  "ADM2483 RxD Pin") \
    Pin(PinModBusDE,        PB14,       DigitalOutputPin,           1.0,    0.0,    false,  false,  "ADM2483 DE Pin")
// clang-format on
