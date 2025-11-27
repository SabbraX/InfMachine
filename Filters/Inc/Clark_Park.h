#ifndef INC_CLARK_PARK_H
#define INC_CLARK_PARK_H


typedef struct Currents_t
{
    float Iu;
    float Iv;
    float Iw;
}Currents_t;

typedef struct Clarke_t{
    float Ialpha;
    float Ibeta;
    //reverse Clarke
    float Valpha;
    float Vbeta;
}Clarke_t;

typedef struct Park_t{
    float Id;
    float Iq;
    //reverse Park
    float Vd;
    float Vq;
}Park_t;

void ADCtoCurrent(Currents_t* Currents, int ADCvalIu,int ADCvalIv,int ADCvalIw);
void ClarkeTransform(Currents_t* Currents, Clarke_t* Clarke);
void ParkTransform(Clarke_t* Clarke, Park_t* Park, float theta);
void ReverseParkTransform(Clarke_t* Clarke, Park_t* Park, float theta);
void ReverseClarkeTransform(Clarke_t* Clarke, float *Va, float *Vb, float *Vc);

#endif
