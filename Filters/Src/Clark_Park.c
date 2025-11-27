#include <math.h>

#include <Clark_Park.h>

#define SHUT_RESISTANCE     50.0f
#define MAXVOLTAGE          3.3f
#define MAXADC              4095
#define VDC                 48
//int -> uint16_t dönüşümü olacak
void ADCtoCurrent(Currents_t* Currents, int ADCvalIu,int ADCvalIv,int ADCvalIw)
{
    Currents->Iu = (MAXVOLTAGE/MAXADC)*ADCvalIu;
    Currents->Iv = (MAXVOLTAGE/MAXADC)*ADCvalIv;
    Currents->Iw = (MAXVOLTAGE/MAXADC)*ADCvalIw;
}

void ClarkeTransform(Currents_t* Currents, Clarke_t* Clarke)
{
    Clarke->Ialpha = Currents->Iu - 0.5f * (Currents->Iv + Currents->Iw);
    Clarke->Ibeta = 0.8660254f * (Currents->Iv - Currents->Iw);
}

void ParkTransform(Clarke_t* Clarke, Park_t* Park, float theta)
{
    float cos_theta = cosf(theta);
    float sin_theta = sinf(theta);

    Park->Id = Clarke->Ialpha * cos_theta + Clarke->Ibeta * sin_theta;
    Park->Iq = -Clarke->Ialpha * sin_theta + Clarke->Ibeta * cos_theta;
}
/*
* Kütüphanenin buraya kadar olan kısmında yapılanlar
1-> Şönt direnci üzerinden gelen ADC verileri akıma çevirildi ve motorun kontrolü için gerekli geri besleme akımları alındı
2-> SVPWM için gerekli olan dönüşümlerden olan Clarke ve Park dönüşümleri yapıldı
3-> Aşağıdaki fonksiyon kullaanılarak (PID.c'de mevcut) sistemi PI seviyesinde çalıştırmalıyız.
Park->Vd = PID_Begin(&pid_d, Id_meas, Id_ref);
Park->Vq = PID_Begin(&pid_q, Iq_meas, Iq_ref);
Böylece SVPWM için gerekli olan değerlere sahip olacağız.
*/
void ReverseParkTransform(Clarke_t* Clarke, Park_t* Park, float theta)
{
    float cosT = cosf(theta);
    float sinT = sinf(theta);

    Clarke->Valpha =  Park->Vd * cosT - Park->Vq * sinT;
    Clarke->Vbeta  =  Park->Vd * sinT + Park->Vq * cosT;
}

void ReverseClarkeTransform(Clarke_t* Clarke, float *Va, float *Vb, float *Vc)
{
    *Va = Clarke->Valpha;
    *Vb = -0.5f * Clarke->Valpha + 0.8660254f * Clarke->Vbeta;
    *Vc = -0.5f * Clarke->Valpha - 0.8660254f * Clarke->Vbeta;
}
/*
*/
