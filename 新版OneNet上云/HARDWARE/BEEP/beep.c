#include "beep.h"

// PA15: 高电平静音，低电平报警
// PA15 默认为 JTDI，需禁用 JTAG 才能作普通 IO
void Beep_Init(void)
{
    GPIO_InitTypeDef g;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE); // 禁用JTAG，保留SWD
    g.GPIO_Pin   = GPIO_Pin_15;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &g);
    GPIO_SetBits(GPIOA, GPIO_Pin_15); // 默认静音
}

void Beep_On(void)  { GPIO_ResetBits(GPIOA, GPIO_Pin_15); }
void Beep_Off(void) { GPIO_SetBits(GPIOA, GPIO_Pin_15); }
