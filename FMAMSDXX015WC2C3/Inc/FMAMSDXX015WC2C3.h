/*
 * FMAMSDXX015WC2C3.h
 *
 *  Created on: Nov 22, 2023
 *      Author: Tunahan Ç.
 */
#include "stm32f4xx.h"

#ifndef INC_FMAMSDXX015WC2C3_H_
#define INC_FMAMSDXX015WC2C3_H_

/*
 * İlgili bütün dökümanlar için:
 * https://automation.honeywell.com/us/en/products/sensing-solutions/sensors/force-sensors/microforce-fma-series#resources
 */

#define DEV_ADR 0x28

#define OUTPUT_MIN 3277     					//%20 değeri (0.2 * 4095)
#define OUTPUT_MAX 13106    					//%80 değeri (0.8 * 4095)
#define RATED_FORCE 15.0f  						//15N maksimum kuvvet

typedef enum {
    SENSOR_STATUS_NORMAL = 0,					//Normal çalışma modu
    SENSOR_STATUS_COMMAND_MODE = 1,				//Komut modu (kullanıcı da olmaması gerekir)
    SENSOR_STATUS_STALE_DATA = 2,				//Eski Veri; arada bir yaşanabilir sürekli olması durumunda sorun var.
    SENSOR_STATUS_DIAGNOSTIC = 3,				//Bağlantı kopması ve ya kısa devre durumunda görünmesi gerekli.
    SENSOR_STATUS_UNKNOWN = -1
} SensorStatus_t;

void FMAMSDXX015WC2C3_DeviceReady(I2C_HandleTypeDef *hi2c);
float FMAMSDXX015WC2C3_readForce(I2C_HandleTypeDef *hi2c, SensorStatus_t *status_out);


#endif /* INC_FMAMSDXX015WC2C3_H_ */
