/*
 *******************************************************************************
 * Copyright (c) 2011-2021, STMicroelectronics
 * All rights reserved.
 *
 * This software component is licensed by ST under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 *******************************************************************************
 */
#pragma once

/*----------------------------------------------------------------------------
 *        Pins
 *----------------------------------------------------------------------------*/

#define PA0 PIN_A0
#define PA1 PIN_A1
#define PA2 PIN_A2
#define PA3 PIN_A3
#define PA4 PIN_A4
#define PA5 PIN_A5
#define PA6 PIN_A6
#define PA7 PIN_A7
#define PA8 8
#define PA9 9
#define PA10 10
#define PA11 11
#define PA12 12
#define PA13 13
#define PA14 14
#define PA15 15
#define PB0 PIN_A8
#define PB1 PIN_A9
#define PB2 18
#define PB3 19
#define PB4 20
#define PB5 21
#define PB6 22
#define PB7 23
#define PB8 24
#define PB9 25
#define PB10 26
#define PB11 27
#define PB12 28
#define PB13 29
#define PB14 30
#define PB15 31
#define PC0 PIN_A10
#define PC1 PIN_A11
#define PC2 PIN_A12
#define PC3 PIN_A13
#define PC4 PIN_A14
#define PC5 PIN_A15
#define PC6 38
#define PC7 39
#define PC8 40
#define PC9 41
#define PC10 42
#define PC11 43
#define PC12 44
#define PC13 45
#define PC14 46
#define PC15 47
#define PD2 48
#define PH0 49
#define PH1 50

// Alternate pins number
#define PA2_ALT1 (PA2 | ALT1)
#define PA3_ALT1 (PA3 | ALT1)

#define NUM_DIGITAL_PINS 50
#define NUM_ANALOG_INPUTS 16

// On-board LED pin number
#ifndef LED_BUILTIN
#define LED_BUILTIN LED1
#endif

// On-board user button
#ifndef USER_BTN
#define USER_BTN PNUM_NOT_DEFINED
#endif

// Timer Definitions
// Use TIM6 when possible as servo and tone don't need GPIO output pin
#ifndef TIMER_TONE
#define TIMER_TONE TIM6
#endif
#ifndef TIMER_SERVO
#define TIMER_SERVO TIM2
#endif

// UART Definitions
#ifndef SERIAL_UART_INSTANCE
#define SERIAL_UART_INSTANCE 1 //Connected to ST-Link
#endif

// Default pin used for 'Serial' instance (ex: ST-Link)
// Mandatory for Firmata
#ifndef PIN_SERIAL_RX
#define PIN_SERIAL_RX PA10
#endif
#ifndef PIN_SERIAL_TX
#define PIN_SERIAL_TX PA9
#endif

/* Extra HAL modules */
#if !defined(HAL_DAC_MODULE_DISABLED)
#define HAL_DAC_MODULE_ENABLED
#endif

/*----------------------------------------------------------------------------
 *        Arduino objects - C++ only
 *----------------------------------------------------------------------------*/

#ifdef __cplusplus
// These serial port names are intended to allow libraries and architecture-neutral
// sketches to automatically default to the correct port name for a particular type
// of use.  For example, a GPS module would normally connect to SERIAL_PORT_HARDWARE_OPEN,
// the first hardware serial port whose RX/TX pins are not dedicated to another use.
//
// SERIAL_PORT_MONITOR        Port which normally prints to the Arduino Serial Monitor
//
// SERIAL_PORT_USBVIRTUAL     Port which is USB virtual serial
//
// SERIAL_PORT_LINUXBRIDGE    Port which connects to a Linux system via Bridge library
//
// SERIAL_PORT_HARDWARE       Hardware serial port, physical RX & TX pins.
//
// SERIAL_PORT_HARDWARE_OPEN  Hardware serial ports which are open for use.  Their RX & TX
//                            pins are NOT connected to anything by default.
#ifndef SERIAL_PORT_MONITOR
#define SERIAL_PORT_MONITOR Serial
#endif
#ifndef SERIAL_PORT_HARDWARE
#define SERIAL_PORT_HARDWARE Serial
#endif
#endif

#define CPU_TEMP_EXISTS                        // defining variables for CPU_TEMP
#define CPU_TEMP_PIN ATEMP                     //
#define CPU_TEMP_TYPE INPUT_ANALOG             //
#define VREF_INT_EXISTS                        // defining variables for VREF_INT
#define VREF_INT_PIN AVREF                     //
#define VREF_INT_TYPE INPUT_ANALOG             //
#define AD_Shunt_EXISTS                        // defining variables for AD_Shunt
#define AD_Shunt_PIN PA0                       //
#define AD_Shunt_GAIN 50                       //
#define AD_Shunt_TYPE INPUT_ANALOG             //
#define MP_C1_EXISTS                           // defining variables for MP_C1
#define MP_C1_PIN PA1                          //
#define MP_C1_GAIN -2                          //
#define MP_C1_TYPE INPUT_ANALOG                //
#define DB06_EXISTS                            // defining variables for DB06
#define DB06_PIN PA15                          //
#define DB06_TYPE OUTPUT                       //
#define MP_C2_EXISTS                           // defining variables for MP_C2
#define MP_C2_PIN PA2                          //
#define MP_C2_GAIN -2                          //
#define MP_C2_TYPE INPUT_ANALOG                //
#define MP_C3_EXISTS                           // defining variables for MP_C3
#define MP_C3_PIN PA3                          //
#define MP_C3_GAIN -2                          //
#define MP_C3_TYPE INPUT_ANALOG                //
#define MP_C4_EXISTS                           // defining variables for MP_C4
#define MP_C4_PIN PA4                          //
#define MP_C4_GAIN -2                          //
#define MP_C4_TYPE INPUT_ANALOG                //
#define AD_Load_sw_EXISTS                      // defining variables for AD_Load_sw
#define AD_Load_sw_PIN PA5                     //
#define AD_Load_sw_GAIN 10                     //
#define AD_Load_sw_TYPE INPUT_ANALOG           //
#define AD_Load_EXISTS                         // defining variables for AD_Load
#define AD_Load_PIN PA6                        //
#define AD_Load_GAIN 10                        //
#define AD_Load_TYPE INPUT_ANALOG              //
#define AD_Charge_EXISTS                       // defining variables for AD_Charge
#define AD_Charge_PIN PA7                      //
#define AD_Charge_GAIN 10                      //
#define AD_Charge_TYPE INPUT_ANALOG            //
#define Load_switched_Switch_EXISTS            // defining variables for Load_switched_Switch
#define Load_switched_Switch_PIN PA8           //
#define Load_switched_Switch_INVERT true       //
#define Load_switched_Switch_TYPE INPUT_PULLUP //
#define Vrev3V_EXISTS                          // defining variables for Vrev3V
#define Vrev3V_PIN PB0                         //
#define Vrev3V_TYPE VREF_INT_EXTERN            //
#define DB04_EXISTS                            // defining variables for DB04
#define DB04_PIN PB1                           //
#define DB04_TYPE INPUT                        //
#define BU_C4_EXISTS                           // defining variables for BU_C4
#define BU_C4_PIN PB10                         //
#define BU_C4_TYPE OUTPUT                      //
#define LED5_EXISTS                            // defining variables for LED5
#define LED5_PIN PB11                          //
#define LED5_TYPE OUTPUT                       //
#define LED4_EXISTS                            // defining variables for LED4
#define LED4_PIN PB12                          //
#define LED4_TYPE OUTPUT                       //
#define LED3_EXISTS                            // defining variables for LED3
#define LED3_PIN PB13                          //
#define LED3_TYPE OUTPUT                       //
#define LED2_EXISTS                            // defining variables for LED2
#define LED2_PIN PB14                          //
#define LED2_TYPE OUTPUT                       //
#define LED1_EXISTS                            // defining variables for LED1
#define LED1_PIN PB15                          //
#define LED1_TYPE OUTPUT                       //
#define DB05_EXISTS                            // defining variables for DB05
#define DB05_PIN PB2                           //
#define DB05_TYPE OUTPUT                       //
#define GPO_Charge_EXISTS                      // defining variables for GPO_Charge
#define GPO_Charge_PIN PB3                     //
#define GPO_Charge_TYPE OUTPUT                 //
#define GPO_Load_EXISTS                        // defining variables for GPO_Load
#define GPO_Load_PIN PB4                       //
#define GPO_Load_TYPE OUTPUT                   //
#define MR_On_EXISTS                           // defining variables for MR_On
#define MR_On_PIN PB5                          //
#define MR_On_TYPE OUTPUT                      //
#define MR_Off_EXISTS                          // defining variables for MR_Off
#define MR_Off_PIN PB6                         //
#define MR_Off_TYPE OUTPUT                     //
#define BU_C1_EXISTS                           // defining variables for BU_C1
#define BU_C1_PIN PB7                          //
#define BU_C1_TYPE OUTPUT                      //
#define BU_C2_EXISTS                           // defining variables for BU_C2
#define BU_C2_PIN PB8                          //
#define BU_C2_TYPE OUTPUT                      //
#define BU_C3_EXISTS                           // defining variables for BU_C3
#define BU_C3_PIN PB9                          //
#define BU_C3_TYPE OUTPUT                      //
#define MP_Load_sw_U_EXISTS                    // defining variables for MP_Load_sw_U
#define MP_Load_sw_U_PIN PC0                   //
#define MP_Load_sw_U_GAIN -7                   //
#define MP_Load_sw_U_TYPE INPUT_ANALOG         //
#define MP_Load_U_EXISTS                       // defining variables for MP_Load_U
#define MP_Load_U_PIN PC1                      //
#define MP_Load_U_GAIN -7                      //
#define MP_Load_U_TYPE INPUT_ANALOG            //
#define GPO_Load_sw_EXISTS                     // defining variables for GPO_Load_sw
#define GPO_Load_sw_PIN PC10                   //
#define GPO_Load_sw_TYPE OUTPUT                //
#define GPO_1_EXISTS                           // defining variables for GPO_1
#define GPO_1_PIN PC11                         //
#define GPO_1_TYPE OUTPUT                      //
#define GPO_2_EXISTS                           // defining variables for GPO_2
#define GPO_2_PIN PC12                         //
#define GPO_2_TYPE OUTPUT                      //
#define DB07_EXISTS                            // defining variables for DB07
#define DB07_PIN PC13                          //
#define DB07_TYPE OUTPUT                       //
#define GPO_3_EXISTS                           // defining variables for GPO_3
#define GPO_3_PIN PC14                         //
#define GPO_3_TYPE OUTPUT                      //
#define GPO_4_EXISTS                           // defining variables for GPO_4
#define GPO_4_PIN PC15                         //
#define GPO_4_TYPE OUTPUT                      //
#define MP_Batt_U_EXISTS                       // defining variables for MP_Batt_U
#define MP_Batt_U_PIN PC2                      //
#define MP_Batt_U_GAIN -7                      //
#define MP_Batt_U_TYPE INPUT_ANALOG            //
#define MP_Charge_EXISTS                       // defining variables for MP_Charge
#define MP_Charge_PIN PC3                      //
#define MP_Charge_GAIN -7                      //
#define MP_Charge_TYPE INPUT_ANALOG            //
#define AD_Virtual_Gnd_EXISTS                  // defining variables for AD_Virtual_Gnd
#define AD_Virtual_Gnd_PIN PC4                 //
#define AD_Virtual_Gnd_TYPE INPUT_ANALOG       //
#define DB03_EXISTS                            // defining variables for DB03
#define DB03_PIN PC5                           //
#define DB03_TYPE INPUT                        //
#define Temp_EXISTS                            // defining variables for Temp
#define Temp_PIN PC6                           //
#define Temp_TYPE INPUT_PULLDOWN               //
#define VE_Bus_BMSLoadDisconnect_EXISTS        // defining variables for VE_Bus_BMSLoadDisconnect
#define VE_Bus_BMSLoadDisconnect_PIN PC7       //
#define VE_Bus_BMSLoadDisconnect_TYPE OUTPUT   //
#define VE_Bus_BMSChargeDisconnect_EXISTS      // defining variables for VE_Bus_BMSChargeDisconnect
#define VE_Bus_BMSChargeDisconnect_PIN PC8     //
#define VE_Bus_BMSChargeDisconnect_TYPE OUTPUT //
#define Main_Switch_EXISTS                     // defining variables for Main_Switch
#define Main_Switch_PIN PC9                    //
#define Main_Switch_INVERT true                //
#define Main_Switch_TYPE INPUT_PULLUP          //
#define DB08_EXISTS                            // defining variables for DB08
#define DB08_PIN PD2                           //
#define DB08_TYPE OUTPUT                       //
#define DB01_EXISTS                            // defining variables for DB01
#define DB01_PIN PH0                           //
#define DB01_TYPE INPUT                        //
#define DB02_EXISTS                            // defining variables for DB02
#define DB02_PIN PH1                           //
#define DB02_TYPE INPUT                        //
