#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "onenet.h"
#include "esp8266.h"
#include "OLED.h"
#include "ds18b20.h"
#include "gy302.h"
#include "soil.h"
#include "beep.h"
#include <stdio.h>

// ==================== 种子培育室阈值定义 ====================
// 报警条件：超过上限 或 低于下限 时触发蜂鸣器
//
// 温度：适宜 20~30°C
//   TEMP_HIGH ≥ 35°C → 高温报警（灼伤）
//   TEMP_LOW  ≤ 15°C → 低温报警（冻伤）
#define TEMP_HIGH   35.0f
#define TEMP_LOW    15.0f
//

#define LUX_HIGH    800
#define LUX_LOW     200
//
// 土壤湿度：适宜 50~80%
//   SOIL_HIGH ≥ 90% → 过湿报警（烂根）
//   SOIL_LOW  ≤ 40% → 过干报警（缺水）
#define SOIL_HIGH   90
#define SOIL_LOW    40
// ==========================================================

// 全局传感器数据（onenet.c 通过 extern 访问）
float    g_temp = 0;
float    g_lux  = 0;
float    g_soil = 0;

char g_debug_msg[32] = "";

// 调试标志（暂未使用，保留兼容性）
uint8_t g_recv_flag = 0;
uint8_t g_get_flag = 0;
uint8_t g_reply_flag = 0;

int main(void)
{
    unsigned short timeCount = 0;
    unsigned char *dataPtr = NULL;

    delay_init();
    Usart2_Init(115200);
    OLED_Init();
    DS18B20_Init();
    GY302_Init();
    Soil_Init();
    Beep_Init();

    OLED_ShowString(1, 1, "WiFi...");
    OLED_ShowString(2, 1, "Connecting");
    ESP8266_Init();

    OLED_Clear();
    OLED_ShowString(1, 1, "MQTT...");
    while(OneNet_DevLink())
        delay_ms(500);
    
    OneNet_Subscribe();
    delay_ms(500);
    
    OLED_Clear();
    OLED_ShowString(1, 1, "Temp:      ");
    OLED_ShowString(2, 1, "Lux:       ");
    OLED_ShowString(3, 1, "Soil:      ");
    OLED_ShowString(4, 1, "                ");

    while(1)
    {
        {
            float t = DS18B20_GetTemp();
            if(t > -98.0f) g_temp = t;
            else g_temp = 0.0f;
        }
        g_lux  = (float)GY302_GetLux();
        g_soil = (float)Soil_GetPercent();

        // OLED 显示（4行，带单位）
        // ShowFNum(行, 起始列, 值, 整数位数+小数位数, 小数位数)
        OLED_ShowString(1, 1, "Temp:");
        OLED_ShowFNum(1, 6, g_temp, 4, 1);     // +25.5C     (符号+3位整数+1位小数=5字符宽度)
        OLED_ShowString(1, 12, "C");

        OLED_ShowString(2, 1, "Lux: ");
        OLED_ShowNum(2, 6, (uint32_t)g_lux, 5); //    320lx   (5位整数无符号)
        OLED_ShowString(2, 12, "lx");

        OLED_ShowString(3, 1, "Soil:");
        OLED_ShowFNum(3, 6, g_soil, 3, 1);     // +65.0%     (符号+2位整数+1位小数=4字符宽度)
        OLED_ShowString(3, 12, "%");

        // 阈值报警（超过上限 或 低于下限）
        if(g_temp >= TEMP_HIGH || g_temp <= TEMP_LOW ||
           g_lux  >= (float)LUX_HIGH  || g_lux <= (float)LUX_LOW ||
           g_soil >= (float)SOIL_HIGH || g_soil <= (float)SOIL_LOW)
            Beep_On();
        else
            Beep_Off();

        // 每 3s 上传一次（100ms * 30）
        if(++timeCount >= 30)
        {
            OneNet_SendData();
            timeCount = 0;
            ESP8266_Clear();
        }

        dataPtr = ESP8266_GetIPD(0);
        if(dataPtr != NULL)
        {
            OneNet_RevPro(dataPtr);
        }

        if(g_debug_msg[0]) {
            OLED_ShowString(4, 1, "              ");
            OLED_ShowString(4, 1, g_debug_msg);
        }

        delay_ms(100);
    }
}
