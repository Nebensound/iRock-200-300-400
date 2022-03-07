# iRock Modbus

This is the first documentation of iRock ModBus for the time being wrote manually.
|Adress |Name	             |Registertype  |Type        |
|-------|--------------------|--------------|------------|
|      0|ModBus_Data_Version |InputRegister |uint16_t    |
|      1|ModBus_MP_C1        |InputRegister |float       | 
|      3|ModBus_MP_C1        |InputRegister |float       |
|      5|ModBus_MP_C1        |InputRegister |float       |
|      7|ModBus_MP_C2        |InputRegister |float       | 
|      9|ModBus_MP_C2        |InputRegister |float       |
|     11|ModBus_MP_C2        |InputRegister |float       |
|     13|ModBus_MP_C3        |InputRegister |float       | 
|     15|ModBus_MP_C3        |InputRegister |float       |
|     17|ModBus_MP_C3        |InputRegister |float       |
|     19|ModBus_MP_C4        |InputRegister |float       | 
|     21|ModBus_MP_C4        |InputRegister |float       |
|     23|ModBus_MP_C4        |InputRegister |float       |
|      0|ModBus_BU_C1        |DiscreteInput |bool        |
|      1|ModBus_BU_C2        |DiscreteInput |bool        |
|      2|ModBus_BU_C3        |DiscreteInput |bool        |
|      3|ModBus_BU_C4        |DiscreteInput |bool        |
|     25|ModBus_CPU_TEMP     |InputRegister |float       | 
|     27|ModBus_Temp_L       |InputRegister |float       | 
|     29|ModBus_Temp_L_sw    |InputRegister |float       | 
|     31|ModBus_Temp_C       |InputRegister |float       | 
|     33|ModBus_AD_Charge    |InputRegister |float       | 
|     35|ModBus_AD_Load      |InputRegister |float       | 
|     37|ModBus_AD_Load_sw   |InputRegister |float       | 
|     39|ModBus_AD_Shunt     |InputRegister |float       | 
|      4|ModBus_Alarm        |DiscreteInput |bool        |
|      5|ModBus_C_discon     |DiscreteInput |bool        |
|      6|ModBus_L_discon     |DiscreteInput |bool        |
|      7|ModBus_L_sw_discon  |DiscreteInput |bool        |