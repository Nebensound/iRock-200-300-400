# iRock Modbus

This is the first documentation of iRock ModBus for the time being wrote manually.
|Adress |Name	                    |Registertype  |Type        |
|-------|---------------------------|--------------|------------|
|      0|ModBus_Data_Version        |InputRegister |uint16_t    |
|      1|ModBus_MP_C1_Value         |InputRegister |float       | 
|      3|ModBus_MP_C1_Max           |InputRegister |float       |
|      5|ModBus_MP_C1_Min           |InputRegister |float       |
|      7|ModBus_MP_C2_Value         |InputRegister |float       | 
|      9|ModBus_MP_C2_Max           |InputRegister |float       |
|     11|ModBus_MP_C2_Min           |InputRegister |float       |
|     13|ModBus_MP_C3_Value         |InputRegister |float       | 
|     15|ModBus_MP_C3_Max           |InputRegister |float       |
|     17|ModBus_MP_C3_Min           |InputRegister |float       |
|     19|ModBus_MP_C4_Value         |InputRegister |float       | 
|     21|ModBus_MP_C4_Max           |InputRegister |float       |
|     23|ModBus_MP_C4_Min           |InputRegister |float       |
|      0|ModBus_BU_C1               |DiscreteInput |bool        |
|      1|ModBus_BU_C2               |DiscreteInput |bool        |
|      2|ModBus_BU_C3               |DiscreteInput |bool        |
|      3|ModBus_BU_C4               |DiscreteInput |bool        |
|     25|ModBus_CPU_TEMP_Value      |InputRegister |float       | 
|     27|ModBus_Temp_L_Value        |InputRegister |float       | 
|     29|ModBus_Temp_L_sw_Value     |InputRegister |float       | 
|     31|ModBus_Temp_C_Value        |InputRegister |float       | 
|     33|ModBus_AD_Charge_Value     |InputRegister |float       | 
|     35|ModBus_AD_Load_Value       |InputRegister |float       | 
|     37|ModBus_AD_Load_sw_Value    |InputRegister |float       | 
|     39|ModBus_AD_Shunt_Value      |InputRegister |float       | 
|      4|ModBus_Alarm               |DiscreteInput |bool        |
|      5|ModBus_C_discon            |DiscreteInput |bool        |
|      6|ModBus_L_discon            |DiscreteInput |bool        |
|      7|ModBus_L_sw_discon         |DiscreteInput |bool        |