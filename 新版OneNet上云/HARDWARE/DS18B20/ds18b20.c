#include "ds18b20.h"
#include "delay.h"

#define DQ_PORT GPIOA
#define DQ_PIN  GPIO_Pin_1

#define DQ_HIGH()  GPIO_SetBits(DQ_PORT, DQ_PIN)
#define DQ_LOW()   GPIO_ResetBits(DQ_PORT, DQ_PIN)
#define DQ_READ()  GPIO_ReadInputDataBit(DQ_PORT, DQ_PIN)

static void DQ_OUT(void)
{
	GPIO_InitTypeDef g;
	g.GPIO_Pin   = DQ_PIN;
	g.GPIO_Mode  = GPIO_Mode_Out_PP;
	g.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(DQ_PORT, &g);
}

static void DQ_IN(void)
{
	GPIO_InitTypeDef g;
	g.GPIO_Pin  = DQ_PIN;
	g.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(DQ_PORT, &g);
}

void DS18B20_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	DQ_OUT();
	DQ_HIGH();
}

uint8_t DS18B20_Reset(void)
{
	uint8_t ret;
	DQ_OUT();
	DQ_LOW();
	delay_us(480);
	DQ_HIGH();
	DQ_IN();
	delay_us(60);
	ret = !DQ_READ();
	delay_us(420);
	DQ_OUT();
	DQ_HIGH();
	return ret;
}

static void DS18B20_WriteByte(uint8_t dat)
{
	uint8_t i;
	DQ_OUT();
	for(i = 0; i < 8; i++)
	{
		DQ_LOW();
		delay_us(2);
		if(dat & 0x01) DQ_HIGH();
		delay_us(60);
		DQ_HIGH();
		delay_us(2);
		dat >>= 1;
	}
}

static uint8_t DS18B20_ReadByte(void)
{
	uint8_t i, dat = 0;
	for(i = 0; i < 8; i++)
	{
		dat >>= 1;
		DQ_OUT();
		DQ_LOW();
		delay_us(2);
		DQ_HIGH();
		DQ_IN();
		delay_us(12);
		if(DQ_READ()) dat |= 0x80;
		delay_us(50);
	}
	return dat;
}

float DS18B20_GetTemp(void)
{
	uint8_t tL, tH;
	int16_t raw;

	if(!DS18B20_Reset()) return -99.0f;
	DS18B20_WriteByte(0xCC);
	DS18B20_WriteByte(0x44);
	// delay_ms(750)在非OS模式下SysTick 24位溢出(750000*9>16777215)
	// 拆分为多次小延时
	{ uint16_t i; for(i = 0; i < 10; i++) delay_ms(75); }

	if(!DS18B20_Reset()) return -99.0f;
	DS18B20_WriteByte(0xCC);
	DS18B20_WriteByte(0xBE);

	tL  = DS18B20_ReadByte();
	tH  = DS18B20_ReadByte();
	raw = (int16_t)((tH << 8) | tL);

	if(raw == 0x0550) return -99.0f;

	return (float)raw * 0.0625f;
}
