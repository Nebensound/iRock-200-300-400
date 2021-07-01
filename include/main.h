#ifndef MAIN_H
#define MAIN_H

// pow function using integers
int powint(
    int base,    // base: in exampel 2^12 base would be 2
    int exponent // exponent: in exampel 2^12 base would be 12
);

// Macro to mor easyly define scales
#define SCALE(a, b, c, d) \
    {                     \
        a, b, c, d        \
    }

// Macro to more easyly define limits
#define LIMIT(a, b, c, d, e) \
    {                        \
        a, b, c, d, e        \
    }

#ifndef DB06_PIN
#define DB06_PIN PNUM_NOT_DEFINED
#endif
#ifndef BU_4_PIN
#define BU_4_PIN PNUM_NOT_DEFINED
#endif
#ifndef LED5_PIN
#define LED5_PIN PNUM_NOT_DEFINED
#endif
#ifndef LED4_PIN
#define LED4_PIN PNUM_NOT_DEFINED
#endif
#ifndef LED3_PIN
#define LED3_PIN PNUM_NOT_DEFINED
#endif
#ifndef LED2_PIN
#define LED2_PIN PNUM_NOT_DEFINED
#endif
#ifndef LED1_PIN
#define LED1_PIN PNUM_NOT_DEFINED
#endif
#ifndef DB05_PIN
#define DB05_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_Charge_PIN
#define GPO_Charge_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_Load_PIN
#define GPO_Load_PIN PNUM_NOT_DEFINED
#endif
#ifndef MR_On_PIN
#define MR_On_PIN PNUM_NOT_DEFINED
#endif
#ifndef MR_Off_PIN
#define MR_Off_PIN PNUM_NOT_DEFINED
#endif
#ifndef BU_C1_PIN
#define BU_C1_PIN PNUM_NOT_DEFINED
#endif
#ifndef BU_C2_PIN
#define BU_C2_PIN PNUM_NOT_DEFINED
#endif
#ifndef BU_C3_PIN
#define BU_C3_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_Load_sw_PIN
#define GPO_Load_sw_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_1_PIN
#define GPO_1_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_2_PIN
#define GPO_2_PIN PNUM_NOT_DEFINED
#endif
#ifndef DB07_PIN
#define DB07_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_3_PIN
#define GPO_3_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_4_PIN
#define GPO_4_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_5_PIN
#define GPO_5_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPO_6_PIN
#define GPO_6_PIN PNUM_NOT_DEFINED
#endif
#ifndef DB08_PIN
#define DB08_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPI_4_PIN
#define GPI_4_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPI_2_PIN
#define GPI_2_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPI_3_PIN
#define GPI_3_PIN PNUM_NOT_DEFINED
#endif
#ifndef DB04_PIN
#define DB04_PIN PNUM_NOT_DEFINED
#endif
#ifndef DB03_PIN
#define DB03_PIN PNUM_NOT_DEFINED
#endif
#ifndef Temp_PIN
#define Temp_PIN PNUM_NOT_DEFINED
#endif
#ifndef GPI_1_PIN
#define GPI_1_PIN PNUM_NOT_DEFINED
#endif
#ifndef DB01_PIN
#define DB01_PIN PNUM_NOT_DEFINED
#endif
#ifndef DB02_PIN
#define DB02_PIN PNUM_NOT_DEFINED
#endif
#ifndef AD_Shunt_PIN
#define AD_Shunt_PIN PNUM_NOT_DEFINED
#endif
#ifndef MP_C1_PIN
#define MP_C1_PIN PNUM_NOT_DEFINED
#endif
#ifndef MP_C2_PIN
#define MP_C2_PIN PNUM_NOT_DEFINED
#endif
#ifndef MP_C3_PIN
#define MP_C3_PIN PNUM_NOT_DEFINED
#endif
#ifndef MP_C4_PIN
#define MP_C4_PIN PNUM_NOT_DEFINED
#endif
#ifndef AD_Load_sw_PIN
#define AD_Load_sw_PIN PNUM_NOT_DEFINED
#endif
#ifndef AD_Load_PIN
#define AD_Load_PIN PNUM_NOT_DEFINED
#endif
#ifndef AD_Charge_PIN
#define AD_Charge_PIN PNUM_NOT_DEFINED
#endif
#ifndef MP_Load_sw_U_PIN
#define MP_Load_sw_U_PIN PNUM_NOT_DEFINED
#endif
#ifndef MP_Load_U_PIN
#define MP_Load_U_PIN PNUM_NOT_DEFINED
#endif
#ifndef MP_Batt_U_PIN
#define MP_Batt_U_PIN PNUM_NOT_DEFINED
#endif
#ifndef MP_Charge_PIN
#define MP_Charge_PIN PNUM_NOT_DEFINED
#endif
#ifndef AD_Virtual_Gnd_PIN
#define AD_Virtual_Gnd_PIN PNUM_NOT_DEFINED
#endif

#ifndef Vrev3V_PIN
#define Vrev3V_PIN PNUM_NOT_DEFINED
#endif

#ifndef USB_N_PIN
#define USB_N_PIN PNUM_NOT_DEFINED
#endif
#ifndef USB_P_PIN
#define USB_P_PIN PNUM_NOT_DEFINED
#endif

#ifndef SWDIO_PIN
#define SWDIO_PIN PNUM_NOT_DEFINED
#endif
#ifndef SWCLK_PIN
#define SWCLK_PIN PNUM_NOT_DEFINED
#endif

#ifndef AD_Shunt_GAIN
#define AD_Shunt_GAIN 1
#endif // AD_Shunt_GAIN

#ifndef MP_C1_GAIN
#define MP_C1_GAIN 1
#endif // MP_C1_GAIN

#ifndef MP_C2_GAIN
#define MP_C2_GAIN 1
#endif // MP_C2_GAIN

#ifndef MP_C3_GAIN
#define MP_C3_GAIN 1
#endif // MP_C3_GAIN

#ifndef MP_C4_GAIN
#define MP_C4_GAIN 1
#endif // MP_C4_GAIN

#ifndef AD_Load_sw_GAIN
#define AD_Load_sw_GAIN 1
#endif // AD_Load_sw_GAIN

#ifndef AD_Load_GAIN
#define AD_Load_GAIN 1
#endif // AD_Load_GAIN

#ifndef AD_Charge_GAIN
#define AD_Charge_GAIN 1
#endif // AD_Charge_GAIN

#ifndef MP_Load_sw_U_GAIN
#define MP_Load_sw_U_GAIN 1
#endif // MP_Load_sw_U_GAIN

#ifndef MP_Load_U_GAIN
#define MP_Load_U_GAIN 1
#endif // MP_Load_U_GAIN

#ifndef MP_Batt_U_GAIN
#define MP_Batt_U_GAIN 1
#endif // MP_Batt_U_GAIN

#ifndef MP_Charge_GAIN
#define MP_Charge_GAIN 1
#endif // MP_Charge_GAIN

#ifndef AD_Virtual_Gnd_GAIN
#define AD_Virtual_Gnd_GAIN 1
#endif // AD_Virtual_Gnd_GAIN

#ifndef ATEMP_GAIN
#define ATEMP_GAIN 1
#endif // ATEMP_GAIN

#ifndef AD_Shunt_SCALE
#define AD_Shunt_SCALE SCALE(0, 0, 1, 1)
#endif // AD_Shunt_SCALE

#ifndef MP_C1_SCALE
#define MP_C1_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#endif // MP_C1_SCALE

#ifndef MP_C2_SCALE
#define MP_C2_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#endif // MP_C2_SCALE
#ifndef MP_C3_SCALE
#define MP_C3_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#endif // MP_C3_SCALE

#ifndef MP_C4_SCALE
#define MP_C4_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#endif // MP_C4_SCALE

#ifndef AD_Load_sw_SCALE
#define AD_Load_sw_SCALE \
    {                    \
        0, 0, 1, 1       \
    }
#endif // AD_Load_sw_SCALE

#ifndef AD_Load_SCALE
#define AD_Load_SCALE \
    {                 \
        0, 0, 1, 1    \
    }
#endif // AD_Load_SCALE

#ifndef AD_Charge_SCALE
#define AD_Charge_SCALE \
    {                   \
        0, 0, 1, 1      \
    }
#endif // AD_Charge_SCALE

#ifndef MP_Load_sw_U_SCALE
#define MP_Load_sw_U_SCALE \
    {                      \
        0, 0, 1, 1         \
    }
#endif // MP_Load_sw_U_SCALE

#ifndef MP_Load_U_SCALE
#define MP_Load_U_SCALE \
    {                   \
        0, 0, 1, 1      \
    }
#endif // MP_Load_U_SCALE

#ifndef MP_Batt_U_SCALE
#define MP_Batt_U_SCALE \
    {                   \
        0, 0, 1, 1      \
    }
#endif // MP_Batt_U_SCALE

#ifndef MP_Charge_SCALE
#define MP_Charge_SCALE \
    {                   \
        0, 0, 1, 1      \
    }
#endif // MP_Charge_SCALE

#ifndef AD_Virtual_Gnd_SCALE
#define AD_Virtual_Gnd_SCALE \
    {                        \
        0, 0, 1, 1           \
    }
#endif // AD_Virtual_Gnd_SCALE

#ifndef ATEMP_SCALE
#define ATEMP_SCALE \
    {               \
        0, 0, 1, 1  \
    }
#endif // ATEMP_SCALE
#endif // MAIN_H