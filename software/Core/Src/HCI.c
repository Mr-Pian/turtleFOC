//
// Created by mambo on 2025/11/29.
//
#include "HCI.h"

#include "bldc_driver.h"
#include "beep/beep.h"
#include "lcd/lcd.h"
#include "sensors.h"
#include <stdio.h>
#include "math.h"
#include "ec/soft_encoder.h"

// 必要结构体定义
struct button_obj_t ecbt_1;
struct button_obj_t ecbt_2;
struct button_obj_t ecbt_3;
struct button_obj_t ecbt_4;
struct button_obj_t ecbt_5;

// 必要变量定义
uint8_t btn_data = 0;
uint8_t motor_enable_flag = 0;
static char str_buf[32];


/****************   Button 控制开始   ****************/
uint8_t read_button_pin(uint8_t button_id)
{
    switch (button_id)
    {
        case ENCODER:
            return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7);
        case BUTTON_1:
            return HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin);
        case BUTTON_2:
            return HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin);
        case BUTTON_3:
            return HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin);
        case BUTTON_4:
            return HAL_GPIO_ReadPin(KEY4_GPIO_Port, KEY4_Pin);
        default:
            return 0;
    }
}

uint8_t flag = 0;

void Handle_btn_event(void)
{
    /**** button1 ****/
    btn_data = get_button_key_value(&ecbt_1);
    if (btn_data == 0x02)//短按
    {
        ;
    }
    /**** button1 ****/
    /**** button2 ****/
    uint8_t btn_data_2 = get_button_key_value(&ecbt_2);
    if (btn_data_2 == 0x02)//短按
    {

    }
    /**** button2 ****/
    /**** button3 ****/
    uint8_t btn_data_3 = get_button_key_value(&ecbt_3);
    if (btn_data_3 == 0x02)//短按
    {
        ;
    }
    /**** button3 ****/
    /**** encoder ****/
    uint8_t encoder_key = get_button_key_value(&ecbt_5);
    if (encoder_key == 0x02)//短按
    {
        if (flag == 0)
        {
            flag = 1;
            BLDC_Init();
        }
        else
        {
            flag = 0;
            BLDC_Stop();
        }

    }
    /**** encoder ****/

}

/****************   Button 控制结束   ****************/
/****************    LCD 显示开始    ****************/
// --- 辅助绘图函数 (保持不变) ---
void UI_DrawCard(uint16_t x, uint16_t y, uint16_t w, uint16_t h, char *title)
{
    LCD_Fill(x, y, x + w, y + h, C_CARD_BG);
    LCD_Fill(x, y, x + w, y + 2, C_LABEL);
    if (title) LCD_ShowString(x + 4, y + 5, (uint8_t *) title, C_LABEL, C_CARD_BG, 12, 0);
}

void UI_DrawBar(uint16_t x, uint16_t y, uint16_t w, uint16_t h, float val, float max, uint16_t color)
{
    uint16_t bg_color = 0x0000;
    if (val < 0) val = 0;
    if (val > max) val = max;
    uint16_t fill_w = (uint16_t) (val / max * (float) w);
    if (fill_w > 0) LCD_Fill(x, y, x + fill_w, y + h, color);
    if (fill_w < w) LCD_Fill(x + fill_w, y, x + w, y + h, bg_color);
}

// =================================================================
//  初始化 (调整静态标签位置)
// =================================================================
void UI_Init(void)
{
    LCD_Fill(0, 0, LCD_W, LCD_H, C_BG);

    // 绘制卡片
    UI_DrawCard(5, 5, 115, 60, "POWER");
    UI_DrawCard(125, 5, 110, 60, "THERMAL");
    UI_DrawCard(5, 70, 230, 60, "FOC STATE");

    // --- 上半部分标签 (保持不变) ---
    LCD_ShowString(10, 25, (uint8_t *) "BAT:", C_LABEL, C_CARD_BG, 12, 0);
    LCD_ShowString(10, 45, (uint8_t *) "BUS:", C_LABEL, C_CARD_BG, 12, 0);
    LCD_ShowString(130, 25, (uint8_t *) "NTC:", C_LABEL, C_CARD_BG, 12, 0);
    LCD_ShowString(130, 45, (uint8_t *) "MCU:", C_LABEL, C_CARD_BG, 12, 0);

    // --- 下半部分标签 (左移) ---
    // 目标速度标签
    LCD_ShowString(10, 90, (uint8_t *) "TGT-SPD", C_LABEL, C_CARD_BG, 12, 0);

    // 实际上这里的 "PHASE V" 会被 Refresh 里的 "Ang:..." 覆盖
    // 所以我们可以直接不画，或者画在这占位
    // 坐标从 130 -> 112
    // LCD_ShowString(112, 90, (uint8_t *) "ANGLE", C_LABEL, C_CARD_BG, 12, 0);
}

// =================================================================
//  刷新函数 (解决右侧电流溢出问题)
// =================================================================
void UI_Refresh(void)
{
    static float ibus_filtered = 0.0f;

    // ===========================
    // 1. 上半部分 (保持不变)
    // ===========================
    float bat = my_sensor_data.battery;
    uint16_t bat_color = (bat < 10.8f) ? C_WARN : C_OK;
    sprintf(str_buf, "%4.1fV", bat);
    LCD_ShowString(40, 22, (uint8_t *) str_buf, bat_color, C_CARD_BG, 16, 0);
    UI_DrawBar(85, 25, 30, 10, bat, 12.6f, bat_color);

    float raw_ibus = (float) my_sensor_data.i_bus;
    float ibus_inst = (raw_ibus - ADC_OFFSET) * CURRENT_FACTOR;
    ibus_filtered = ibus_filtered * (1.0f - FILTER_ALPHA) + ibus_inst * FILTER_ALPHA;
    float display_amps = ibus_filtered;
    if (fabsf(display_amps) < 0.05f) display_amps = 0.0f;

    sprintf(str_buf, "%4.2fA", fabsf(display_amps));
    LCD_ShowString(40, 42, (uint8_t *) str_buf, C_POWER, C_CARD_BG, 16, 0);
    UI_DrawBar(85, 45, 30, 10, fabsf(display_amps), 5.0f, C_POWER);

    float ntc = my_sensor_data.ntc_temperature;
    uint16_t ntc_c = (ntc > 60) ? C_WARN : C_OK;
    sprintf(str_buf, "%4.1fC", ntc);
    LCD_ShowString(160, 22, (uint8_t *) str_buf, ntc_c, C_CARD_BG, 16, 0);
    UI_DrawBar(210, 25, 20, 10, ntc, 100.0f, ntc_c);

    float mcu = my_sensor_data.in_temperature;
    sprintf(str_buf, "%4.1fC", mcu);
    LCD_ShowString(160, 42, (uint8_t *) str_buf, C_LABEL, C_CARD_BG, 16, 0);
    UI_DrawBar(210, 45, 20, 10, mcu, 100.0f, C_COLD);

    // ===========================
    // 2. 电机状态卡片 (FOC STATE) - 布局紧凑化
    // ===========================

    // --- (A) 目标速度 (Target Speed) ---
    // 保持在最左侧 x=10
    float target_spd = my_sensor_data.HCI_encoder;
    sprintf(str_buf, "%3.0f", target_spd);
    LCD_ShowString(10, 105, (uint8_t *) str_buf, C_VALUE, C_CARD_BG, 24, 0);// 24号字体宽约 12*5=60px

    // 进度条：左移并缩短
    // 原来 x=80, w=40 (占用 80~120)
    // 现在 x=75, w=30 (占用 75~105) -> 给右边腾出 15px
    UI_DrawBar(70, 112, 35, 10, fabsf(target_spd), ENC_MAX, 0xFFE0);

    // --- (B) 原始编码器角度 (Encoder) ---
    // 整体左移至 x=112 (原来130)
    sprintf(str_buf, "Ang:%5.1f", my_sensor_data.Motor_encoder);
    LCD_ShowString(112, 90, (uint8_t *) str_buf, WHITE, C_CARD_BG, 12, 0);

    // --- (C) 三相电流 (Ia, Ib, Ic) ---
    // 整体左移至 x=112 (原来130)

    // 计算电流值
    float i_a = ((float) my_sensor_data.ABC_current[0]) * CURRENT_FACTOR - ADC_OFFSET;
    float i_b = ((float) my_sensor_data.ABC_current[1]) * CURRENT_FACTOR - ADC_OFFSET;
    float i_c = ((float) my_sensor_data.ABC_current[2]) * CURRENT_FACTOR - ADC_OFFSET;

    // 显示 Ia (红) - 第一列
    sprintf(str_buf, "Ia:%5.2f", i_a);
    LCD_ShowString(112, 105, (uint8_t *) str_buf, 0xF800, C_CARD_BG, 12, 0);
    // 显示 Ib (绿) - 第一列下方
    sprintf(str_buf, "Ib:%5.2f", i_b);
    LCD_ShowString(112, 118, (uint8_t *) str_buf, 0x07E0, C_CARD_BG, 12, 0);

    // 显示 Ic (蓝) - 第二列
    // 原来 x=190, 现在 x=176 (112 + 64px)
    // 176 + 60px(文字宽) = 236 < 240 (安全!)
    sprintf(str_buf, "Ic:%5.2f", i_c);
    LCD_ShowString(176, 105, (uint8_t *) str_buf, 0x001F, C_CARD_BG, 12, 0);

    // 状态灯 (右下角空位)
    // x=220 -> x=225
    uint16_t status_color = (fabsf(display_amps) > 0.1f) ? C_OK : 0x4208;
    LCD_Fill(225, 118, 233, 126, status_color);
}

/****************    LCD 显示结束    ****************/
void HCI_init(void)
{
    // 按钮控制初始化
    button_init(&ecbt_1, read_button_pin, 0, BUTTON_1, NULL, 0);
    button_init(&ecbt_2, read_button_pin, 0, BUTTON_2, NULL, 0);
    button_init(&ecbt_3, read_button_pin, 0, BUTTON_3, NULL, 0);
    button_init(&ecbt_4, read_button_pin, 0, BUTTON_4, NULL, 0);
    button_init(&ecbt_5, read_button_pin, 0, ENCODER, NULL, 0);
    button_start(&ecbt_1);
    button_start(&ecbt_2);
    button_start(&ecbt_3);
    button_start(&ecbt_4);
    button_start(&ecbt_5);
    // LCD初始化
    LCD_Init();
    UI_Init();
    // LCD_Fill(0, 0, LCD_W, LCD_H, WHITE);// 填充纯色背景
    // LCD_ShowString(0, 0, (uint8_t *) "Hello world", BLACK, WHITE, 24, 0);
    //开机蜂鸣
    //StartMusic();
}
