/*
 * DRV8825_Driver.h
 *
 *  Created on: May 21, 2024
 *      Author: Tunahan
 */

#ifndef INC_DRV8825_DRIVER_H_
#define INC_DRV8825_DRIVER_H_

#include "stm32f4xx.h"
#include <stdbool.h>
#include "main.h"

#define EN_Pin GPIO_PIN_7
#define EN_GPIO_Port GPIOE
#define DIR_Pin GPIO_PIN_8
#define DIR_GPIO_Port GPIOE
#define M0_Pin GPIO_PIN_5
#define M0_GPIO_Port GPIOA
#define M1_Pin GPIO_PIN_7
#define M1_GPIO_Port GPIOA
#define M2_Pin GPIO_PIN_6
#define M2_GPIO_Port GPIOA

typedef enum StepMode {
    FULL_STEP,
    HALF_STEP,
    QUARTER_STEP,
    MICRO_8_STEP,
    MICRO_16_STEP,
    MICRO_32_STEP
} StepMode;

typedef enum Direction{
    Left,
    Right,
 } Direction;

 typedef enum OnOff{
    On,
    Off,
 } OnOff;

/* true sağ, false sol
*/
void DRV8825_LR(Direction LR);

/* true başlat, false durdur
*/
void DRV8825_ENABLE(OnOff OC);

/* Step moduna göre pin durumlarını ayarlayan fonksiyon
    FULL_STEP,
    HALF_STEP,
    QUARTER_STEP,
    MICRO_8_STEP,
    MICRO_16_STEP,
    MICRO_32_STEP
*/
void DRV8825_StepMode(StepMode mode);

#endif /* INC_DRV8825_DRIVER_H_ */
