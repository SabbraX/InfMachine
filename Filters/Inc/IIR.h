#ifndef INC_IIR_H_
#define INC_IIR_H_

#include "stm32f407xx.h"

typedef struct LowPass_Filter{
    float coeffiency;
    float output;
}LowPass_Filter;

typedef struct BandPass_Filter{
    float coeffiency;
    float prevInput;
    float prevOutput;
}BandPass_Filter;

void LowPass_Init(LowPass_Filter* Filter, float coef);
float LowPass_Imp(LowPass_Filter* Filter, float Input);
void BandPass_Init(BandPass_Filter* Filter, float coef);
float BandPass_Imp(BandPass_Filter* Filter, float Input);


#endif
