#ifndef PINOUT_H
#define PINOUT_H
#ifndef DIGETS
#define DIGETS 6
#endif // DIGETS
#include "Arduino.h"

// Human readable Hardwares. nucleo (Developmentplatform) needs to be the first and lastHardware the last.
enum hardwareversion{nucleo, V1, lastHardware};

// Initialise hardware
extern byte hardware;

// Human readable Pin Types
enum pintype{none, Output, Input, Rese_Switch, AD_In, Ref_Out, SW, usb};

// Human readabel Arguments for every signal
enum signals{DB07 = none + 1, GPO_3, GPO_4, DB01, DB02, MP_Load_sw_U, MP_Load_U, MP_Batt_U, MP_Charge, AD_Shunt, MP_C1, MP_C2, MP_C3, MP_C4, AD_Load, AD_Load_sw, AD_Charge, AD_VirtualGnd, DB03,Vrev3V, DB04, DB05, BU_4, LED5, LED4, LED3, LED2, LED1, Temp, GPO_5, GPO_6, GPI_1, GPI_2, GPI_3, GPI_4, USB_N, USB_P, SWDIO, SWCLK, DB06, GPO_Load_sw, GPO_1, GPO_2, DB08, GPO_Charge, GPO_Load , MR_On, MR_Off, BU_C1, BU_C2, BU_C3, lastpin};


extern int powint(int base, int exponent);

struct pin {
  String name;
  byte type;
  byte pin;
  short int gain;
};
const byte maxpins = lastpin - 1;
extern struct pin pins[maxpins];
#endif // PINOUT_H