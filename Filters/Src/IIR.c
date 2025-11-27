#include "IIR.h"
/*
 * Coef değeri ayarlanır ve diğer değerler sıfılanır
 */
void LowPass_Init(LowPass_Filter* Filter, float coef)
{
    if(coef <= 0.0f) Filter->coeffiency = 0.0f;
    else if(coef >= 1.0f) Filter->coeffiency = 1.0f;
    else Filter->coeffiency = coef;
}
/*
 * Y(n) = X(n)*(1-A)+ Y(n-1)*A formülünün uygulanması
 */
float LowPass_Imp(LowPass_Filter* Filter, float Input)
{
    Filter->output = ((1.0f-Filter->coeffiency)*Input)+(Filter->coeffiency*Filter->output);

    return Filter->output;
}
/*
 * Coef değeri ayarlanır ve diğer değerler sıfılanır
 */
void BandPass_Init(BandPass_Filter* Filter, float coef){

    if(coef <= 0.0f) Filter->coeffiency = 0.0f;
    else if(coef >= 1.0f) Filter->coeffiency = 1.0f;
    else Filter->coeffiency = coef;

    Filter->prevInput = 0.0f;
    Filter->prevOutput = 0.0f;
}
/*
 * Y(n) = (1-A)*X(n-1)+A*Y(n-1) formülünün uygulanması
 */
float BandPass_Imp(BandPass_Filter* Filter, float Input){

    float output = (1.0f-Filter->coeffiency)*(Input-Filter->prevInput)+Filter->coeffiency*Filter->prevOutput;

    Filter->prevInput = Input;
    Filter->prevOutput = output;

    return output;
}
