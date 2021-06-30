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

// Define Signal names
#define DB07 PC13
#define GPO_3 PC14
#define GPO_4 PC15
#define DB01 PH0
#define DB02 PH1
#define MP_Load_sw_U PC0
#define MP_Load_U PC1
#define MP_Batt_U PC2
#define MP_Charge PC3
#define AD_Shunt PA0
#define MP_C1 PA1
#define MP_C2 PA2
#define MP_C3 PA3
#define MP_C4 PA4
#define AD_Load_sw PA5
#define AD_Load PA6
#define AD_Charge PA7
#define AD_Virtual_Gnd PC4
#define DB03 PC5
#define Vrev3V PB0
#define DB04 PB1
#define DB05 PB2
#define BU_4 PB10
#define LED5 PB11
#define LED4 PB12
#define LED3 PB13
#define LED2 PB14
#define LED1 PB15
#define Temp PC6
#define GPO_5 PC7
#define GPO_6 PC8
#define GPI_1 PC9
#define GPI_2 PA8
#define USB_N PA11
#define USB_P PA12
#define SWDIO PA13
#define SWCLK PA14
#define DB06 PA15
#define GPO_Load_sw PC10
#define GPO_1 PC11
#define GPO_2 PC12
#define DB08 PD2
#define GPO_Charge PB3
#define GPO_Load PB4
#define MR_On PB5
#define MR_Off PB6
#define BU_C1 PB7
#define BU_C2 PB8
#define BU_C3 PB9

// Define Signal Gains
#define AD_Shunt_GAIN 50
#define MP_C1_GAIN -2
#define MP_C2_GAIN -2
#define MP_C3_GAIN -2
#define MP_C4_GAIN -2
#define AD_Load_sw_GAIN 10
#define AD_Load_GAIN 10
#define AD_Charge_GAIN 10
#define MP_Load_sw_U_GAIN -7
#define MP_Load_U_GAIN -7
#define MP_Batt_U_GAIN -7
#define MP_Charge_GAIN -7
#define AD_Virtual_Gnd_GAIN 0
#define ATEMP_GAIN 0

// Define Signal Scales
#define AD_Shunt_SCALE                                                                                                 \
    {                                                                                                                  \
        5 / 10 * powint(10, DIGETS), -200 * powint(10, DIGETS), 25 / 10 * powint(10, DIGETS), 200 * powint(10, DIGETS) \
    }
#define MP_C1_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#define MP_C2_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#define MP_C3_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#define MP_C4_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#define AD_Load_sw_SCALE \
    {                    \
        0, 0, 1, 1       \
    }
#define AD_Load_SCALE \
    {                 \
        0, 0, 1, 1    \
    }
#define AD_Charge_SCALE \
    {                   \
        0, 0, 1, 1      \
    }
#define MP_Load_sw_U_SCALE \
    {                      \
        0, 0, 1, 1         \
    }
#define MP_Load_U_SCALE \
    {                   \
        0, 0, 1, 1      \
    }
#define MP_Batt_U_SCALE \
    {                   \
        0, 0, 1, 1      \
    }
#define MP_Charge_SCALE \
    {                   \
        0, 0, 1, 1      \
    }
#define AD_Virtual_Gnd_SCALE \
    {                        \
        0, 0, 1, 1           \
    }
#define ATEMP_SCALE \
    {               \
        0, 0, 1, 1  \
    }
