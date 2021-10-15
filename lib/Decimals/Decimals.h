/**
 * @file Decimals.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief Simple Fixed Point Decimal Number Library
 *
 * Copyright (c) Nebensound GmbH 2021
 */
#pragma once
#include <Arduino.h>

static inline const long Power10(const unsigned int n) {
  switch (n) {
    case 0: return 1;
    case 1: return 10;
    case 2: return 100;
    case 3: return 1000;
    case 4: return 10000;
    case 5: return 100000;
    case 6: return 1000000;
    case 7: return 10000000;
    case 8: return 100000000;
    case 9: return 1000000000;
    default: return 0;
  }
}

class Dec {
  long IntValue;
  byte Decs;
public:
  inline Dec() {
    IntValue = 0;
    Decs = 2;
  };
  inline Dec(const Dec Value, byte Decimals = 2) {
    Decs = (Decimals > 9) ? 9 : Decimals;
    if (Value.GetDecimals() > Decs) {
      IntValue = Value.GetIntValue() / Power10(Value.GetDecimals()-Decs);
    } else if (Value.GetDecimals() < Decs) {
      IntValue = Value.GetIntValue() * Power10(Decs-Value.GetDecimals());
    } else {
      IntValue = Value.GetIntValue();
    }
  };
  inline Dec(long Value, byte Decimals = 2) {
    Decs = (Decimals > 9) ? 9 : Decimals;
    IntValue = Value * Power10(Decs);
  };
  inline Dec(int Value, byte Decimals = 2) {
    Decs = (Decimals > 9) ? 9 : Decimals;
    IntValue = Value * Power10(Decs);
  };
  inline Dec(unsigned int Value, byte Decimals = 2) {
    Decs = (Decimals > 9) ? 9 : Decimals;
    IntValue = Value * Power10(Decs);
  };
  inline Dec(unsigned long Value, byte Decimals = 2) {
    Decs = (Decimals > 9) ? 9 : Decimals;
    IntValue = Value * Power10(Decs);
  };
  inline Dec(float Value, byte Decimals = 2) {
    Decs = (Decimals > 9) ? 9 : Decimals;
    IntValue = (long)(Value * ((float)Power10(Decs)));
  };
  inline Dec(double Value, byte Decimals = 2) {
    Decs = (Decimals > 9) ? 9 : Decimals;
    IntValue = (long)(Value * ((double)Power10(Decs)));
  };
  inline Dec(const char* Value, byte Decimals = 2) {
    Decs = (Decimals > 9) ? 9 : Decimals;
//    IntValue = Value * Power10(Decs);
  };
  inline ~Dec() {
  };
  inline Dec operator+ (Dec Value) {
    Dec Result(IntValue,Decs);
    if (Value.GetDecimals() > Decs) {
      Result.IntValue = IntValue + Value.GetIntValue() / Power10(Value.GetDecimals()-Decs);
    } else if (Value.GetDecimals() < Decs) {
      Result.IntValue = IntValue + Value.GetIntValue() * Power10(Decs-Value.GetDecimals());
    } else {
      Result.IntValue = IntValue + Value.GetIntValue();
    }
    return Result;
  };
  inline Dec operator- (Dec Value) {
    Dec Result(IntValue,Decs);
    if (Value.GetDecimals() > Decs) {
      Result.IntValue = IntValue - Value.GetIntValue() / Power10(Value.GetDecimals()-Decs);
    } else if (Value.GetDecimals() < Decs) {
      Result.IntValue = IntValue - Value.GetIntValue() * Power10(Decs-Value.GetDecimals());
    } else {
      Result.IntValue = IntValue - Value.GetIntValue();
    }
    return Result;
  };
  inline Dec operator* (Dec Value) {
    Dec Result(IntValue,Decs);
    Result.IntValue = (IntValue * Value.GetIntValue()) / Power10(Value.GetDecimals());
    return Result;
  };
  inline Dec operator/ (Dec Value) {
    Dec Result(IntValue,Decs);
    if (Value.GetDecimals() > Decs) {
      Result.IntValue = IntValue / Value.GetIntValue() / Power10(Value.GetDecimals()-Decs);
    } else if (Value.GetDecimals() < Decs) {
      Result.IntValue = IntValue / Value.GetIntValue() * Power10(Decs-Value.GetDecimals());
    } else {
      Result.IntValue = IntValue / Value.GetIntValue();
    }
    return Result;
  };

  inline byte GetDecimals() {
    return Decs;
  };
  inline long GetIntValue() {
    return IntValue;
  };
  inline long GetInt() {
    return (IntValue / Power10(Decs));
  };
  inline long GetFrac() {
    return (IntValue % Power10(Decs));
  };
  inline double GetDouble() {
    return (((double)IntValue) / ((double)Power10(Decs)));
  };
};
