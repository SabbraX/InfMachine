#include <stdio.h>

#include "PID.h"
/*
 * Başlangıç pozisyonlarının ayarlanması
 */
void PID_Init(PIDController* pid, float kp, float kd, float ki)
{
    pid->Error          = 0.0f;
    pid->PreviousError  = 0.0f;
    pid->PreviousTime   = 0;
    pid->TotalError     = 0.0f;
    pid->Output         = 0.0f;
    pid->Integrator     = 0.0f;
    pid->KD				= kd;
    pid->KI				= ki;
    pid->KP				= kp;
}
/*
 * Aslında hem begin hem update ileride fonksiyon adı güncellenebilir
 * CONTROL LVL == 0 -> Sadece P çalışır
 * 		P = Error*KP
 * 		Çıkış = P
 * CONTROL LVL == 1 -> Çalışmaya I eklenir ve PI olur.
 * 		I(n) = I(n-1)+0.5f*KI*deltatime*(Error(n) - Error(n-1))
 * 		ÇIKIŞ = P+I
 * CONTROL LVL == 2 -> Çalışmaya D eklenir ve PID olur.
 * 		D(n) = KD*(Measurement(n)- Measurement(n-1)/ deltatime
 * 		ÇIKIŞ = P+I+D
 */
float PID_Begin(PIDController* pid, float Measurement, float setpoint, uint32_t time){

	pid->SetPoint 	= setpoint;
    pid->OutputMin 	= setpoint-25;
    pid->OutputMax 	= setpoint+25;

#if(CONTROL_LVL >=0)	//Only P
    pid->Measurement 	= Measurement;
    pid->Error 			= pid->SetPoint - pid->Measurement;
    float proportional 	= pid->Error* pid->KP;
    pid->Output 		= proportional;
#endif

#if(CONTROL_LVL >=1)	// PI
    pid->CurrentTime 	= time;
	float deltaTime 	= (pid->CurrentTime - pid->PreviousTime) * 0.001f; // milisaniyeden saniyeye çeviri
	if (deltaTime <= 0) deltaTime = 0.001f;  // Minimum deltaTime
//    float deltaTime = SAMPLE_TIME_MS;
    pid->Integrator = pid->Integrator + 0.5f * pid->KI*deltaTime*(pid->Error+pid->PreviousError);

    if (pid->Integrator > pid->OutputMax) pid->Integrator = pid->OutputMax;
    else if (pid->Integrator < pid->OutputMin) pid->Integrator = pid->OutputMin;
    pid->Output +=pid->Integrator;

#endif

#if(CONTROL_LVL>=2)		// PID
    pid->derivative = pid->KD * (pid->Measurement - pid->prevMeasurement) / deltaTime;
    pid->Output += pid->derivative;
#endif

    if (pid->Output > pid->OutputMax) {

        pid->Output = pid->OutputMax;
    } else if (pid->Output < pid->OutputMin) {

        pid->Output = pid->OutputMin;
    }
    pid->PreviousError       = pid->Error;
    pid->prevMeasurement     = pid->Measurement;
    pid->PreviousTime        = pid->CurrentTime;

    return pid->Output;
}


