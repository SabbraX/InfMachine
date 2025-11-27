/*
 * BME280.h
 *
 *  Created on: Dec 3, 2024
 *      Author: SbX
 */

#ifndef INC_BME280_H_
#define INC_BME280_H_

#include "BME280_Configurate.h"


#if 		SDO_REG == 1
#define 	BME280_ADD 				0x77
#endif

#if 		SDO_REG == 0
#define 	BME280_ADD 				0x76
#endif

#define		BME280_hum_lsb 			0xFE
#define		BME280_hum_msb			0xFD
#define		BME280_temp_xlsb		0xFC
#define		BME280_temp_lsb			0xFB
#define		BME280_temp_msb			0xFA
#define		BME280_press_xlsb		0xF9
#define		BME280_press_lsb		0xF8
#define		BME280_press_msb		0xF7
#define		BME280_config			0xF5
#define		BME280_ctrl_meas		0xF4
#define		BME280_status			0xF3
#define		BME280_ctrl_hum			0xF2
#define		BME280_ID				0xD0
#define 	BME280_Reset			0xE0
#define		BME280_CalibAddT		0x88
#define 	BME280_CalibAddH		0xE1
#define		BME280_SoftRstID		0xB6

//OverSampling Ayalarları

#define BME280_OVERSAMPLING_NONE  	0x00
#define BME280_OVERSAMPLING_1    	0x01
#define BME280_OVERSAMPLING_2     	0x02
#define BME280_OVERSAMPLING_4     	0x03
#define BME280_OVERSAMPLING_8     	0x04
#define BME280_OVERSAMPLING_16    	0x05

//Cihazın Çalışma Modu

#define BME280_SLEEP_OP_MODE		0X00
#define	BME280_FORCED_OP_MODE		0x01
#define	BME280_NORMAL_OP_MODE		0x03

//Config Register STANDBY**********

#define	BME280_STANBY_0_5			0x00
#define	BME280_STANBY_6_25			0x01
#define	BME280_STANBY_125			0x02
#define	BME280_STANBY_250			0x03
#define	BME280_STANBY_500			0x04
#define	BME280_STANBY_1000			0x05
#define	BME280_STANBY_10			0x06
#define	BME280_STANBY_20			0x07

//Config Register IIR Filter

#define BME280_IIR_OFF				0x00
#define	BME280_IIR_2				0x01
#define	BME280_IIR_4				0x02
#define	BME280_IIR_8				0x03
#define	BME280_IIR_16				0x04

//Config Register 3 Wire SPI Enable
#define SPI_EN_ON					0x01
#define SPI_EN_OFF					0x00
//Status Register

#define BME280_STATUS_MEASURING   	0x08
#define BME280_STATUS_IM_UPDATE   	0x01

//Maths

#define toPsi 						0.145037738

typedef struct {
    uint16_t 	dig_T1;
    int16_t 	dig_T2;
    int16_t 	dig_T3;
    uint16_t 	dig_P1;
    int16_t 	dig_P2;
    int16_t 	dig_P3;
    int16_t 	dig_P4;
    int16_t 	dig_P5;
    int16_t 	dig_P6;
    int16_t 	dig_P7;
    int16_t 	dig_P8;
    int16_t 	dig_P9;
    uint8_t 	dig_H1;
    int16_t 	dig_H2;
    uint8_t 	dig_H3;
    int16_t 	dig_H4;
    int16_t 	dig_H5;
    int8_t 		dig_H6;
} BME280_CalibData;

void BME280_Init(I2C_HandleTypeDef* hi2c);
double BME280_HUMUDITY(uint32_t rawData_H, int32_t t_fine, BME280_CalibData* calibData);
double BME280_PRESSURE(uint32_t rawData_P, int32_t t_fine, BME280_CalibData* calibData);
double BME280_TEMPATURE(uint32_t rawData_T, int32_t* t_fine, BME280_CalibData* calibData);
uint32_t BME280_RawPress(I2C_HandleTypeDef* hi2c);
uint32_t BME280_RawTemp(I2C_HandleTypeDef* hi2c);
uint16_t BME280_RawHum(I2C_HandleTypeDef* hi2c);
void BME280_ReadCalibrationData(I2C_HandleTypeDef* hi2c, BME280_CalibData* calibData);





#endif /* INC_BME280_H_ */
