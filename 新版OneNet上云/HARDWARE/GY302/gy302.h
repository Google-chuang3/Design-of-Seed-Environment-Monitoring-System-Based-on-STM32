#ifndef __GY302_H
#define __GY302_H
#include "stm32f10x.h"

void     GY302_Init(void);
uint16_t GY302_GetLux(void);

#endif
