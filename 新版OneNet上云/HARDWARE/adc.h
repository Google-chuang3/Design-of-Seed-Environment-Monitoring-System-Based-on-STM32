#ifndef _adc_H
#define _adc_H

#include "stm32f10x.h"

void adc1_init(void);
void adc2_init(void);
uint16_t AD_GetValue(uint8_t ADC_Channel);

#endif
