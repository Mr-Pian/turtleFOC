//
// Created by mambo on 2025/11/29.
//

#include "HCI.h"
#include "adc.h"
#include "as5048a.h"
#include "beep/beep.h"
#include "bldc_driver.h"
#include "dac.h"
#include "delay.h"
#include "lcd/lcd.h"
#include "main.h"
#include "opamp.h"
#include "rgb/rgb.h"
#include "sensors.h"
#include "stdio.h"
#include "time.h"
#include "foc.h"
#include "usart.h"

// static void _FOC_SetVoltageOpenLoop(float target_voltage, float angle_el)
// {
//     // 假设母线电压 12V
//     float _limit = 12.0f;
//     float _Ua = target_voltage * cosf(angle_el);
//     float _Ub = target_voltage * sinf(angle_el);
//
//     // 反 Clark + SVPWM (简单实现)
//     float v_alpha = _Ua;
//     float v_beta = _Ub;
//
//     float v_a = v_alpha;
//     float v_b = -0.5f * v_alpha + 0.866025f * v_beta;
//     float v_c = -0.5f * v_alpha - 0.866025f * v_beta;
//
//     // 归一化到 0~1 (假设 Vbus=12)
//     // 加上 0.5 偏置
//     float da = (v_a / _limit) + 0.5f;
//     float db = (v_b / _limit) + 0.5f;
//     float dc = (v_c / _limit) + 0.5f;
//
//     // 写入寄存器
//     __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, (uint16_t)(da * TIM1->ARR));
//     __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, (uint16_t)(db * TIM1->ARR));
//     __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, (uint16_t)(dc * TIM1->ARR));
// }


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
    // Sensor初始化
    sensors_init();
    // HCI初始化
    HCI_init();
    //  定时器初始化
    HAL_TIM_Base_Start_IT(&htim16);// 高优先级时基
    HAL_TIM_Base_Start_IT(&htim15);// 中优先级时基
    HAL_TIM_Base_Start_IT(&htim17);// 低优先级时基

    BLDC_Init();
    //motor1.state = FOC_STATE_IDLE;

    FOC_AutoCalibrate(&motor1);
    BLDC_Stop();
    //motor1.state = FOC_STATE_RUN;
    motor1.id_target = 0.0f;
    motor1.iq_target = -0.2f;// 给一点点力矩试试
    /***************初始化结束****************/

    // _FOC_SetVoltageOpenLoop(2.5f, 0);

    /***************主循环开始****************/
    while (1)
    {
        delay_ms(10);
    }
    /***************主循环结束****************/
}
