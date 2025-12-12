#ifndef __FOC_H
#define __FOC_H

#include <math.h>
#include "main.h"

// --- PI控制器结构体 ---
typedef struct
{
    float Kp;// 比例系数
    float Ki;// 积分系数
    float integral;// 积分累加项 (历史误差)
    float out_limit;// 输出限幅 (通常是母线电压 / sqrt(3))
    float int_limit;// 积分限幅 (防饱和 Anti-windup)
} PI_Controller_t;

typedef enum
{
    FOC_STATE_IDLE,// 0: 空闲/校准模式 (中断不计算FOC)
    FOC_STATE_RUN// 1: 运行模式 (中断正常跑FOC)
} FOC_State_e;

// --- FOC主句柄 ---
typedef struct
{
    // 1. 输入状态
    float i_a;// A相电流 (A)
    float i_b;// B相电流 (A)
    float i_c;// C相电流 (A)
    float dc_bus_voltage;// 母线电压 (V)
    float mechanical_angle;// 机械角度 (0~2PI)

    // 2. 过程变量 (这是给你调试看的)
    float electrical_angle;// 电角度 (0~2PI)
    float sine, cosine;// 电角度的正余弦

    float i_alpha, i_beta;// Clark变换后的电流
    float i_d, i_q;// Park变换后的电流 (旋转坐标系)

    // 3. 控制目标 (设定值)
    float id_target;// 目标D轴电流 (通常为0，弱磁时<0)
    float iq_target;// 目标Q轴电流 (控制力矩)

    // 4. PID输出 (电压)
    float v_d, v_q;// PID计算出的需要施加的电压
    float v_alpha, v_beta;// 反Park后的电压

    // 5. 最终输出 (占空比 0.0 ~ 1.0)
    float duty_a;
    float duty_b;
    float duty_c;

    // 6. 子模块
    PI_Controller_t pid_d;// D轴电流环
    PI_Controller_t pid_q;// Q轴电流环

    // 7. 电机参数
    int pole_pairs;// 极对数

    // [新增关键参数]
    float zero_offset;// 零点偏移 (弧度)
    int8_t sensor_direction;// 编码器方向 (1 或 -1)
    FOC_State_e state;// 运行状态

} FOC_Handle_t;

// --- 函数声明 ---
void FOC_Init(FOC_Handle_t *foc, int pole_pairs, float kp, float ki);
void FOC_Run(FOC_Handle_t *foc);
void FOC_Align(FOC_Handle_t *foc);
// [新增] 自动校准函数声明
void FOC_AutoCalibrate(FOC_Handle_t *foc);

#endif