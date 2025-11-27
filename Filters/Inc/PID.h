#ifndef INC_PID_H
#define INC_PID_H

#include "stm32f407xx.h"
#include <stdint.h>

/*PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID PID*/
#define CONTROL_LVL		1 // 0->P 1->PI 2->PID
#define SAMPLE_TIME_MS	2

#define KP_VALUE     	0.8f
#define KD_VALUE      	0.01f
#define KI_VALUE      	0.5f

typedef struct PIDController {
    float KP;
    float KD;
    float KI;

    float SetPoint;
    float Measurement;
    float prevMeasurement;

    float Error;
    float PreviousError;
    float TotalError;
    float Integrator;
    float derivative;

    float Output;
    float OutputMin;
    float OutputMax;

    uint32_t PreviousTime;
    uint32_t CurrentTime;

} PIDController;

void PID_Init(PIDController* pid, float kp, float kd, float ki);
float PID_Begin(PIDController* pid, float Measurement, float setpoint, uint32_t time);

#endif
