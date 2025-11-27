/*
 * FMAMSDXX015WC2C3.c
 *
 *  Created on: Nov 22, 2023
 *      Author: Tunahan Ç.
 *
 *İLK YAZDIĞIM KÜTÜPHANE 22.11.2023 BİR GÜN DENEYECEĞIZ AMA HANGİ GÜN				@SbX
 *UPDATE --> ÇALIŞIYOR 15.12.2023								@SbX
 *UPDATE --> ÖNCEKİ SÜRÜM HATALI ÇALIŞIYORDU GÜNCELLEME YAPILDI 26.11.2024			@SbX
 *UPDATE --> TESTİ YAPILDI ÇALIŞIYOR 27.11.2024							@SbX
 *UPDATE --> FONKSİYON COMMENTLERİ DÜZENLENDİ 28.11.2024					@SbX
 *UPDATE --> ARTIK SensorStatus_t *status_out İLE STATUS BİTLERİ DE DIŞARIDAN OKUNUYOR.		@SbX
 *UPDATE --> MAİNDEN ÇAĞIRILAN FONKSİYONUN ADI DEĞİŞTİRİLDİ ARTIK DAHA AÇIKLAYICI 29.11.2024	@SbX
 */

#include "FMAMSDXX015WC2C3.h"
#include "main.h"
#include <stdio.h>


void FMAMSDXX015WC2C3_DeviceReady(I2C_HandleTypeDef *hi2c)
{
	HAL_StatusTypeDef status =  HAL_I2C_IsDeviceReady(hi2c, DEV_ADR << 1, 1, 100);
	if(status != HAL_OK){
	}
}
/*
 *  * İç fonksiyon -> FMAMSDXX015WC2C3_MemRead'de kullanıldı
 *
 * Status bitlerini (S1-S0) okuyan fonksiyon
 * S1-S0-B13-B12-B11-B10-B9-B8-B7-B6-B5-B4-B3-B2-B1-B0 (@Honeywell: I2C Communications with Honeywell Digital Output Force Sensors)
 * @rawData = Birleştirilmiş 14bit data kütüphane içinde kullanılacak fonksiyon
 */
SensorStatus_t FMAMSDXX015WC2C3_CheckStatus(uint16_t rawData)
{
    uint8_t statusBits = (rawData >> 14) & 0x03; // En üst 2 biti maskelemek için kaydır ve 0x03 ile AND yap
    switch (statusBits) {
        case 0b00: return SENSOR_STATUS_NORMAL;
        case 0b01: return SENSOR_STATUS_COMMAND_MODE;
        case 0b10: return SENSOR_STATUS_STALE_DATA;
        case 0b11: return SENSOR_STATUS_DIAGNOSTIC;
        default: return SENSOR_STATUS_UNKNOWN; // Beklenmeyen durum
    }
}

/*
 * İç fonksiyon -> FMAMSDXX015WC2C3_MemRead'de kullanıldı
 *
 * Kuvveti hesaplayan fonksiyon
 * S1-S0-B13-B12-B11-B10-B9-B8-B7-B6-B5-B4-B3-B2-B1-B0 (@Honeywell: I2C Communications with Honeywell Digital Output Force Sensors)
 * @FourteenbitData: B0-B13 bitlerinin birleştirilmiş hali
 *
 */

float FMAMSDXX015WC2C3_CalculateForce(uint16_t FourteenbitData)
{
    if (FourteenbitData < OUTPUT_MIN || FourteenbitData > OUTPUT_MAX) {
        // Değer aralık dışında, burada hata veya sınır kuvvet döndürülebilir
        return -1.0f;
    }

    // (@Honeywell: I2C Communications with Honeywell Digital Output Force Sensors)
    float Force = ((float)(FourteenbitData - OUTPUT_MIN) * RATED_FORCE) / (OUTPUT_MAX - OUTPUT_MIN);
    return Force;
}
/*
 * @retVal: Okunan Newton bazlı değeri gösteren fonksiyon.
 * main.c'den çağıralacak tek fonksiyon.
 * Hem status bitleri, hem sensor bitleri okunabilir.
 *
 */
float FMAMSDXX015WC2C3_readForce(I2C_HandleTypeDef *hi2c, SensorStatus_t *status_out)
{
    uint8_t TempData[2] = {0};

//  HAL_StatusTypeDef status = HAL_I2C_Master_Receive_DMA(hi2c, DEV_ADR << 1, TempData, sizeof(TempData));
    HAL_StatusTypeDef status = HAL_I2C_Master_Receive(hi2c, DEV_ADR << 1, TempData, sizeof(TempData), 1000);
    HAL_Delay(5);

    // 16-bit veriyi birleştir
    uint16_t CombinedData = (uint16_t)((TempData[0] << 8) | TempData[1]);

    if (status_out != NULL) {
        *status_out = FMAMSDXX015WC2C3_CheckStatus(CombinedData);
    }

    if (status != HAL_OK) {
        return -1.0f; // Hata durumunda kuvvet hesaplanamaz
    }

    // Sensör durumunu kontrol et
    SensorStatus_t sensorStatus = FMAMSDXX015WC2C3_CheckStatus(CombinedData);
    if (sensorStatus != SENSOR_STATUS_NORMAL) {
    	return -1.0f; // Sensör normal değilse kuvvet hesaplamayı durdur ve uygun bir hata değeri döndür
    }

    // Kuvvet hesapla
    uint16_t FourteenbitData = CombinedData & 0x3FFF; // 14-bit veriyi ayıkla
    float CalculatedForce = FMAMSDXX015WC2C3_CalculateForce(FourteenbitData);
//    CalculatedForce = ((int)(CalculatedForce * 1000 + 0.5)) / 1000.0;
    return CalculatedForce;
}

