#include "gy302.h"
#include "delay.h"

// PB10 = SCL, PB11 = SDA
#define SCL_H  GPIO_SetBits(GPIOB, GPIO_Pin_10)
#define SCL_L  GPIO_ResetBits(GPIOB, GPIO_Pin_10)
#define SDA_H  GPIO_SetBits(GPIOB, GPIO_Pin_11)
#define SDA_L  GPIO_ResetBits(GPIOB, GPIO_Pin_11)
#define SDA_IN GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11)

#define BH1750_ADDR_W  0x46
#define BH1750_ADDR_R  0x47
#define BH1750_POWER_ON    0x01
#define BH1750_CONT_H_MODE 0x10

static void SDA_Output(void)
{
    GPIO_InitTypeDef g = {GPIO_Pin_11, GPIO_Speed_50MHz, GPIO_Mode_Out_OD};
    GPIO_Init(GPIOB, &g);
}

static void SDA_Input(void)
{
    GPIO_InitTypeDef g = {GPIO_Pin_11, GPIO_Speed_50MHz, GPIO_Mode_IN_FLOATING};
    GPIO_Init(GPIOB, &g);
}

static void IIC_Start(void)
{
    SDA_Output(); SDA_H; SCL_H; delay_us(5);
    SDA_L; delay_us(5); SCL_L;
}

static void IIC_Stop(void)
{
    SDA_Output(); SDA_L; SCL_H; delay_us(5); SDA_H; delay_us(5);
}

static uint8_t IIC_WaitAck(void)
{
    uint8_t t = 0;
    SDA_Input(); SCL_H; delay_us(2);
    while(SDA_IN) { if(++t > 250) { IIC_Stop(); return 1; } }
    SCL_L; return 0;
}

static void IIC_SendByte(uint8_t byte)
{
    uint8_t i;
    SDA_Output();
    for(i = 0; i < 8; i++) {
        SCL_L;
        if(byte & 0x80) SDA_H; else SDA_L;
        delay_us(2); SCL_H; delay_us(2);
        byte <<= 1;
    }
    SCL_L;
}

static uint8_t IIC_ReadByte(uint8_t ack)
{
    uint8_t i, byte = 0;
    SDA_Input();
    for(i = 0; i < 8; i++) {
        SCL_L; delay_us(2); SCL_H; delay_us(2);
        byte = (byte << 1) | SDA_IN;
    }
    SCL_L;
    SDA_Output();
    if(ack) SDA_L; else SDA_H;
    delay_us(2); SCL_H; delay_us(2); SCL_L;
    return byte;
}

static void BH1750_Write(uint8_t cmd)
{
    IIC_Start();
    IIC_SendByte(BH1750_ADDR_W);
    IIC_WaitAck();
    IIC_SendByte(cmd);
    IIC_WaitAck();
    IIC_Stop();
}

void GY302_Init(void)
{
    GPIO_InitTypeDef g;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    g.GPIO_Pin   = GPIO_Pin_10 | GPIO_Pin_11;
    g.GPIO_Mode  = GPIO_Mode_Out_OD;
    g.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &g);
    SCL_H; SDA_H;
    BH1750_Write(BH1750_POWER_ON);
    BH1750_Write(BH1750_CONT_H_MODE);
    delay_ms(180);
}

uint16_t GY302_GetLux(void)
{
    uint8_t hi, lo;
    uint16_t raw;

    IIC_Start();
    IIC_SendByte(BH1750_ADDR_R);
    if(IIC_WaitAck()) return 0;
    hi = IIC_ReadByte(1);
    lo = IIC_ReadByte(0);
    IIC_Stop();

    raw = ((uint16_t)hi << 8) | lo;
    return (uint16_t)(raw / 1.2f);
}
