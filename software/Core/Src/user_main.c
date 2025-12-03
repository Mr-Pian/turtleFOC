//
// Created by mambo on 2025/11/29.
//

#include "adc.h"
#include "as5048a.h"
#include "bldc_driver.h"
#include "beep/beep.h"
#include "dac.h"
#include "delay.h"
#include "lcd/lcd.h"
#include "main.h"
#include "opamp.h"
#include "rgb/rgb.h"
#include "stdio.h"
#include "time.h"

int user_main(void)
{
  /***************外设初始化****************/
  delay_init(170);
  // RGB 灯初始化
  RGB_Start();
  RGB_SetColor(0xFFFFFF);
  // 电流采样VREF
  HAL_DAC_SetValue(&hdac3, DAC_CHANNEL_2, DAC_ALIGN_12B_R, 0x0800);
  HAL_DAC_Start(&hdac3, DAC_CHANNEL_2);
  HAL_OPAMP_Start(&hopamp3);
  // LCD初始化
  LCD_Init();
  LCD_Fill(0, 0, LCD_W, LCD_H, WHITE); // 填充纯色背景
  LCD_ShowString(0, 0, (uint8_t*)"Hello world", BLACK, WHITE, 24, 0);
  StartMusic();
  // 定时器初始化
  HAL_TIM_Base_Start_IT(&htim16); // 高优先级时基
  HAL_TIM_Base_Start_IT(&htim17); // 低优先级时基
  // ADC初始化
  HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED); // 单端输入校准
  /***************初始化结束****************/

  float angle = 0.0f;
  BLDC_Init();
  /***************主循环开始****************/
  while (1)
  {
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 100);
    float battery_val = ((float)HAL_ADC_GetValue(&hadc1) * 0.0128993644068f);
    char tmp_str[20];
    sprintf(tmp_str, "Battery: %.2f", battery_val);
    LCD_ShowString(0, 25, tmp_str, BLACK, WHITE, 24, 0);
    angle = AS5048A_GetAngle();
    sprintf(tmp_str, "Angle: %6.2f", angle);
    LCD_ShowString(0, 50, tmp_str, BLACK, WHITE, 24, 0);
    delay_ms(10);
  }
  /***************主循环结束****************/
}
