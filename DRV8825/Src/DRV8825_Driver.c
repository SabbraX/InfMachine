
#include <stdio.h>
#include <stdbool.h>
#include "main.h"
#include <stdlib.h>
#include "DRV8825_Driver.h"

/* true sağ, false sol 
*/
void DRV8825_LR(Direction LR)
{
	DIR_GPIO_Port->BSRR = (LR == Right) ? DIR_Pin : (DIR_Pin << 16);
}
/* true başlat, false durdur    
*/
void DRV8825_ENABLE(OnOff OC)
{
	EN_GPIO_Port->BSRR = (OC == On) ? (EN_Pin << 16) : EN_Pin;
}
/* Step moduna göre pin durumlarını ayarlayan fonksiyon
    FULL_STEP,
    HALF_STEP,
    QUARTER_STEP,
    MICRO_8_STEP,
    MICRO_16_STEP,
    MICRO_32_STEP
*/
void DRV8825_StepMode(StepMode mode)
{
    switch (mode)
    {
        case FULL_STEP:
        	M0_GPIO_Port->BSRR = M0_Pin << 16;  // Reset M0_Pin
        	M1_GPIO_Port->BSRR = M1_Pin << 16;  // Reset M1_Pin
        	M2_GPIO_Port->BSRR = M2_Pin << 16;  // Reset M2_Pin
            break;
        case HALF_STEP:
        	M0_GPIO_Port->BSRR = M0_Pin;        // Set M0_Pin
        	M1_GPIO_Port->BSRR = M1_Pin << 16;  // Reset M1_Pin
        	M2_GPIO_Port->BSRR = M2_Pin << 16;  // Reset M2_Pin
            break;
        case QUARTER_STEP:
        	M0_GPIO_Port->BSRR = M0_Pin << 16;  // Reset M0_Pin
        	M1_GPIO_Port->BSRR = M1_Pin;        // Set M1_Pin
        	M2_GPIO_Port->BSRR = M2_Pin << 16;  // Reset M2_Pin
            break;
        case MICRO_8_STEP:
        	M0_GPIO_Port->BSRR = M0_Pin;        // Set M0_Pin
        	M1_GPIO_Port->BSRR = M1_Pin;        // Set M1_Pin
        	M2_GPIO_Port->BSRR = M2_Pin << 16;  // Reset M2_Pin
            break;
        case MICRO_16_STEP:
        	M0_GPIO_Port->BSRR = M0_Pin << 16;  // Reset M0_Pin
        	M1_GPIO_Port->BSRR = M1_Pin << 16;  // Reset M1_Pin
        	M2_GPIO_Port->BSRR = M2_Pin;        // Set M2_Pin
            break;
        case MICRO_32_STEP:
        	M0_GPIO_Port->BSRR = M0_Pin;  		// Reset M0_Pin
        	M1_GPIO_Port->BSRR = M1_Pin;        // Set M1_Pin
        	M2_GPIO_Port->BSRR = M2_Pin;        // Set M2_Pin
            break;
        default:
        	M0_GPIO_Port->BSRR = M0_Pin << 16;  // Reset M0_Pin
        	M1_GPIO_Port->BSRR = M1_Pin;        // Set M1_Pin
        	M2_GPIO_Port->BSRR = M2_Pin;        // Set M2_Pin
            break;
    }
}
