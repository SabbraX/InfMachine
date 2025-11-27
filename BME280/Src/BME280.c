/*
 * BME280.c
 *
 *  Created on: Dec 3, 2024
 *      Author: Tunahan Ç.
 *
 *	04.12.2024 tarihinde oluşturuldu				@SbX
 *	UPDATE--> Test Başarılı 05.12.2024				@SbX
 */

#include "main.h"
#include "BME280.h"

void BME280_ReadCalibrationData(I2C_HandleTypeDef* hi2c, BME280_CalibData* calibData) {
    uint8_t calibBuffer[26] = {0};
    HAL_I2C_Mem_Read(hi2c, BME280_ADD<<1, BME280_CalibAddT, I2C_MEMADD_SIZE_8BIT, calibBuffer, 26, HAL_MAX_DELAY);

    calibData->dig_T1 = (uint16_t)((calibBuffer[1] << 8) | calibBuffer[0]);
    calibData->dig_T2 = (int16_t)((calibBuffer[3] << 8) | calibBuffer[2]);
    calibData->dig_T3 = (int16_t)((calibBuffer[5] << 8) | calibBuffer[4]);
    calibData->dig_P1 = (uint16_t)((calibBuffer[7] << 8) | calibBuffer[6]);
    calibData->dig_P2 = (int16_t)((calibBuffer[9] << 8) | calibBuffer[8]);
    calibData->dig_P3 = (int16_t)((calibBuffer[11] << 8) | calibBuffer[10]);
    calibData->dig_P4 = (int16_t)((calibBuffer[13] << 8) | calibBuffer[12]);
    calibData->dig_P5 = (int16_t)((calibBuffer[15] << 8) | calibBuffer[14]);
    calibData->dig_P6 = (int16_t)((calibBuffer[17] << 8) | calibBuffer[16]);
    calibData->dig_P7 = (int16_t)((calibBuffer[19] << 8) | calibBuffer[18]);
    calibData->dig_P8 = (int16_t)((calibBuffer[21] << 8) | calibBuffer[20]);
    calibData->dig_P9 = (int16_t)((calibBuffer[23] << 8) | calibBuffer[22]);
    calibData->dig_H1 = calibBuffer[25];

    uint8_t calibBuffer2[7] = {0};
	
    HAL_I2C_Mem_Read(hi2c, BME280_ADD<<1, BME280_CalibAddH, I2C_MEMADD_SIZE_8BIT, calibBuffer2, 7, HAL_MAX_DELAY);

    calibData->dig_H2 = (int16_t)((calibBuffer2[1] << 8) | calibBuffer2[0]);
    calibData->dig_H3 = calibBuffer2[2];
    calibData->dig_H4 = (int16_t)((calibBuffer2[3] << 4) | (calibBuffer2[4] & 0x0F));
    calibData->dig_H5 = (int16_t)((calibBuffer2[5] << 4) | (calibBuffer2[4] >> 4));
    calibData->dig_H6 = (int8_t)calibBuffer2[6];
}

uint16_t BME280_RawHum(I2C_HandleTypeDef* hi2c)
{
	uint8_t temp[2] = {0};
	HAL_I2C_Mem_Read(hi2c, BME280_ADD<<1, BME280_hum_msb, I2C_MEMADD_SIZE_8BIT, temp, 2, HAL_MAX_DELAY);

	uint16_t rawHum = temp[0]<<8|temp[1];
	return rawHum;
}

uint32_t BME280_RawTemp(I2C_HandleTypeDef* hi2c)
{
	uint8_t temp[3] = {0};
	HAL_I2C_Mem_Read(hi2c, BME280_ADD<<1, BME280_temp_msb, I2C_MEMADD_SIZE_8BIT, temp, 3, HAL_MAX_DELAY);

	uint32_t rawTemp = ((uint32_t)temp[0] << 12) | ((uint32_t)temp[1] << 4) | (temp[2] >> 4);
	return rawTemp;
}

uint32_t BME280_RawPress(I2C_HandleTypeDef* hi2c)
{
	uint8_t temp[3] = {0};
	HAL_I2C_Mem_Read(hi2c, BME280_ADD<<1, BME280_press_msb, I2C_MEMADD_SIZE_8BIT, temp, 3, HAL_MAX_DELAY);

	 uint32_t rawPress = ((uint32_t)temp[0] << 12) | ((uint32_t)temp[1] << 4) | (temp[2] >> 4);
	return rawPress;
}


void BME280_Config(I2C_HandleTypeDef* hi2c)
{
    uint8_t sendData = 0;
    uint8_t currentConfig = 0;

    HAL_I2C_Mem_Read(hi2c, BME280_ADD << 1, BME280_config, I2C_MEMADD_SIZE_8BIT, &currentConfig, 1, HAL_MAX_DELAY);
    HAL_Delay(5);
	
    sendData = (currentConfig & 0x02) | (BME280_STANDBY << 5) | (BME280_IIR << 2) | SPI_EN;

    HAL_I2C_Mem_Write(hi2c, BME280_ADD << 1, BME280_config, I2C_MEMADD_SIZE_8BIT, &sendData, 1, HAL_MAX_DELAY);
}

void BME280_ctrlTempPre(I2C_HandleTypeDef* hi2c)
{
	uint8_t sendData = 0;
	sendData =	(BME280_TempOS << 5) | (BME280_PresOS << 2) | BME280_OpMode;

	HAL_I2C_Mem_Write(hi2c, BME280_ADD << 1, BME280_ctrl_meas, I2C_MEMADD_SIZE_8BIT, &sendData, 1, HAL_MAX_DELAY);
}

void BME280_ctrlHum(I2C_HandleTypeDef* hi2c){
	uint8_t sendData = 0;
	uint8_t currentConfig = 0;

    HAL_I2C_Mem_Read(hi2c, BME280_ADD << 1, BME280_config, I2C_MEMADD_SIZE_8BIT, &currentConfig, 1, HAL_MAX_DELAY);
    HAL_Delay(5);

	sendData = (currentConfig & 0xF8)|BME280_HumOS;
	HAL_I2C_Mem_Write(hi2c, BME280_ADD << 1, BME280_ctrl_hum, I2C_MEMADD_SIZE_8BIT, &sendData, 1, HAL_MAX_DELAY);
}

uint8_t BME280_IDApprove(I2C_HandleTypeDef* hi2c){
	uint8_t ID;

	HAL_I2C_Mem_Read(hi2c, BME280_ADD << 1, BME280_ID, I2C_MEMADD_SIZE_8BIT, &ID, 1, HAL_MAX_DELAY);

	return (ID == 0x60) ? 1 : -1;
}

void BME280_SoftReset(I2C_HandleTypeDef* hi2c){
	uint8_t sendData = BME280_SoftRstID;

	HAL_I2C_Mem_Write(hi2c, BME280_ADD << 1, BME280_Reset, I2C_MEMADD_SIZE_8BIT, &sendData, 1, HAL_MAX_DELAY);
}

uint8_t BME280_GetStatus(I2C_HandleTypeDef* hi2c) {
    uint8_t status;
    HAL_I2C_Mem_Read(hi2c, BME280_ADD << 1, BME280_status, I2C_MEMADD_SIZE_8BIT, &status, 1, HAL_MAX_DELAY);
    return status;
}

uint8_t BME280_IsMeasuring(I2C_HandleTypeDef* hi2c) {
    return (BME280_GetStatus(hi2c) & BME280_STATUS_MEASURING);
}

uint8_t BME280_IsUpdating(I2C_HandleTypeDef* hi2c) {
    return (BME280_GetStatus(hi2c) & BME280_STATUS_IM_UPDATE);
}

void BME280_Init(I2C_HandleTypeDef* hi2c)
{
	BME280_SoftReset(hi2c);

	if (BME280_IDApprove(hi2c) == 1)
	{
		BME280_Config(hi2c);
		BME280_ctrlTempPre(hi2c);
		BME280_ctrlHum(hi2c);
	}
	else
	{
		Error_Handler();
	}
}

double BME280_TEMPATURE(uint32_t rawData_T, int32_t* t_fine, BME280_CalibData* calibData)
{
    double var1, var2, T;

    var1 = (((double)rawData_T) / 16384.0 - ((double)calibData->dig_T1) / 1024.0) * ((double)calibData->dig_T2);
    var2 = ((((double)rawData_T) / 131072.0 - ((double)calibData->dig_T1) / 8192.0) *
            (((double)rawData_T) / 131072.0 - ((double)calibData->dig_T1) / 8192.0)) * ((double)calibData->dig_T3);

    *t_fine = (int32_t)(var1 + var2);

    T = (var1 + var2) / 5120.0;

    return T;
}

double BME280_PRESSURE(uint32_t rawData_P, int32_t t_fine, BME280_CalibData* calibData)
{
	double var1, var2, p;
	var1 = ((double)t_fine/2.0) - 64000.0;
	var2 = var1 * var1 * ((double)calibData->dig_P6) / 32768.0;
	var2 = var2 + var1 * ((double)calibData->dig_P5) * 2.0;
	var2 = (var2/4.0)+(((double)calibData->dig_P4) * 65536.0);
	var1 = (((double)calibData->dig_P3) * var1 * var1 / 524288.0 + ((double)calibData->dig_P2) * var1) / 524288.0;
	var1 = (1.0 + var1 / 32768.0)*((double)calibData->dig_P1);
	if (var1 == 0.0)
	{
	return 0;
	}
	p = 1048576.0 - (double)rawData_P;
	p = (p - (var2 / 4096.0)) * 6250.0 / var1;
	var1 = ((double)calibData->dig_P9) * p * p / 2147483648.0;
	var2 = p * ((double)calibData->dig_P8) / 32768.0;
	p = p + (var1 + var2 + ((double)calibData->dig_P7)) / 16.0;
	return p;
}

double BME280_HUMUDITY(uint32_t rawData_H, int32_t t_fine, BME280_CalibData* calibData)
{
	double var_H;
	var_H = (((double)t_fine) - 76800.0);
	var_H = (rawData_H - (((double)calibData->dig_H4) * 64.0 + ((double)calibData->dig_H5) / 16384.0 *
	var_H)) * (((double)calibData->dig_H2) / 65536.0 * (1.0 + ((double)calibData->dig_H6) /
	67108864.0 * var_H *
	(1.0 + ((double)calibData->dig_H3) / 67108864.0 * var_H)));
	var_H = var_H * (1.0 - ((double)calibData->dig_H1) * var_H / 524288.0);
	if (var_H > 100.0)
	var_H = 100.0;
	else if (var_H < 0.0)
	var_H = 0.0;
	return var_H;
}

