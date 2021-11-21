/**
 * @file Charge.cpp
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Methods to deal with the charging
 *
 * Copyright (c) Nebensound GmbH 2021
 */

#include <Charge.h>

void executeCharging(){
    float value;
    SignalTable_Id id[] = { MP_Charge, AD_Shunt, MP_C1, MP_C2, MP_C3, MP_C4, AD_Charge };
    float disconnect[] = { 11, 200, 3.9, 3.9, 3.9, 3.9, 200 };
    float recover[] = { 0, 160, 3.5, 3.5, 3.5, 3.5, 160 };
    bool connection = true;
    for(int i = 0; i < sizeof(id); i++) {
        value = Signals::GetAnalogValue(id[i]);
        if (connection && value >= disconnect[i]){
            connection = false;
        } else if (!connection && value <=recover[i]){
            connection = true;
        }
    }

}