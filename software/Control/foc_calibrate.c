#include "foc.h"
#include "bldc_driver.h" // 引用你的 TIM 设置宏
#include "delay.h"

#include <stdio.h>
#include "sensors.h"

// 辅助：开环设置电压 (SVPWM 的简化版，仅用于校准)
// 给定电压和角度，直接输出 PWM
static void _FOC_SetVoltageOpenLoop(float target_voltage, float angle_el)
{
    // 假设母线电压 12V
    float _limit = 12.0f;
    float _Ua = target_voltage * cosf(angle_el);
    float _Ub = target_voltage * sinf(angle_el);

    // 反 Clark + SVPWM (简单实现)
    float v_alpha = _Ua;
    float v_beta = _Ub;

    float v_a = v_alpha;
    float v_b = -0.5f * v_alpha + 0.866025f * v_beta;
    float v_c = -0.5f * v_alpha - 0.866025f * v_beta;

    // 归一化到 0~1 (假设 Vbus=12)
    // 加上 0.5 偏置
    float da = (v_a / _limit) + 0.5f;
    float db = (v_b / _limit) + 0.5f;
    float dc = (v_c / _limit) + 0.5f;

    // 写入寄存器
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, (uint16_t)(dc * TIM1->ARR));
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, (uint16_t)(db * TIM1->ARR));
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, (uint16_t)(da * TIM1->ARR));
}

/**
 * @brief 全自动校准 (阻塞式，耗时约 2秒)
 */
void FOC_AutoCalibrate(FOC_Handle_t *foc)
{

    // 1. 暂停 FOC 中断干扰
    foc->state = FOC_STATE_IDLE;

    // 设置校准电压 (太小吸不住，太大电机发热)
    // 建议设为 1V ~ 2V
    float cal_voltage = 2.0f;

    // ==========================================
    // 阶段一：检测方向 (Direction)
    // ==========================================

    // 先吸在 0 度
    _FOC_SetVoltageOpenLoop(cal_voltage, 0);
    delay_ms(500);

    // 记录初始机械角度
    float angle_start = my_sensor_data.Motor_encoder;// 假设返回 0~360 浮点

    // 往前转 90 电角度 (PI/2)
    // 分 50 步慢慢转过去，防止失步
    for (int i = 0; i <= 50; i++)
    {
        _FOC_SetVoltageOpenLoop(cal_voltage, (3.14159f / 2.0f) * (float) i / 50.0f);
        HAL_Delay(5);
    }
    delay_ms(200);

    // 记录结束角度
    float angle_end = my_sensor_data.Motor_encoder;

    // 判断方向
    // 注意处理 359 -> 1 的过零点情况
    float diff = angle_end - angle_start;
    if (diff < -180.0f) diff += 360.0f;// 修正过零
    if (diff > 180.0f) diff -= 360.0f;

    if (diff > 0)
    {
        foc->sensor_direction = 1;
    }
    else
    {
        foc->sensor_direction = -1;
    }

    // ==========================================
    // 阶段二：检测零点 (Zero Offset)
    // ==========================================

    // 强行吸在电角度 0 度 (Alpha 轴方向)
    _FOC_SetVoltageOpenLoop(cal_voltage, 0);
    delay_ms(800);
    // 读取此时的机械角度 (弧度制)
    float mech_angle_rad = my_sensor_data.Motor_encoder * (3.14159f / 180.0f);

    // 计算零点
    // 公式: 0 = (Mech * PP * Dir) - Offset
    // => Offset = Mech * PP * Dir
    foc->zero_offset = mech_angle_rad * (float) foc->pole_pairs * (float) foc->sensor_direction;

    // 归一化到 0~2PI (为了美观，不归一化也能用)
    while (foc->zero_offset < 0) foc->zero_offset += 6.28318f;
    while (foc->zero_offset > 6.28318f) foc->zero_offset -= 6.28318f;
    // ==========================================
    // 完成：释放电机，恢复 FOC
    // ==========================================
    _FOC_SetVoltageOpenLoop(0, 0);// 关闭输出
    //
    // //foc->state = FOC_STATE_RUN;// 允许中断接管控制
}