#include "foc.h"

// 辅助宏：限制范围
#define _CONSTRAIN(val, min, max) ((val) < (min) ? (min) : ((val) > (max) ? (max) : (val)))
// 辅助常量：1/sqrt(3)
#define _ONE_OVER_SQRT3  0.57735027f

/**
 * @brief PI控制器计算
 * @why:  FOC的核心是把交流电变成直流量(Id, Iq)来控制。
 * PI控制器的作用就是：我想要Iq=2A，现在实际Iq=1A，误差1A，
 * PID负责计算出"我该给多少电压"才能消除这个误差。
 */
static float PI_Update(PI_Controller_t *pid, float target, float measure)
{
    // 1. 计算误差
    float error = target - measure;

    // 2. 积分项 (I) - 消除稳态误差
    pid->integral += error * pid->Ki;

    // 3. 积分限幅 (Anti-windup)
    // @why: 如果电机卡死或电压不够，积分项会无限累加。
    //       一旦恢复，巨大的积分项会导致超调。必须限制它！
    pid->integral = _CONSTRAIN(pid->integral, -pid->int_limit, pid->int_limit);

    // 4. 计算输出 (P + I)
    float out = (error * pid->Kp) + pid->integral;

    // 5. 输出限幅
    // @why: 我们能施加的最大电压就是母线电压限制的，算再大也没用。
    out = _CONSTRAIN(out, -pid->out_limit, pid->out_limit);

    return out;
}

/**
 * @brief 初始化参数
 */
void FOC_Init(FOC_Handle_t *foc, int pole_pairs, float kp, float ki)
{
    // 清零所有状态
    // ... (可以使用 memset)

    foc->pole_pairs = pole_pairs;
    foc->dc_bus_voltage = 12.0f;// 默认值，运行时应实时更新

    // 配置 PID 参数
    foc->pid_d.Kp = kp;
    foc->pid_d.Ki = ki;
    foc->pid_q.Kp = kp;
    foc->pid_q.Ki = ki;

    // 限制电压输出幅度 (SVPWM最大利用率是 Vbus / sqrt(3))
    // 为了安全，可以先设小一点，比如 Vbus/2
    float voltage_limit = 6.3f;
    foc->pid_d.out_limit = voltage_limit;
    foc->pid_d.int_limit = voltage_limit / 2.0f;
    foc->pid_q.out_limit = voltage_limit;
    foc->pid_q.int_limit = voltage_limit / 2.0f;
}

/**
 * @brief FOC 主循环 (需在 ADC 中断中调用)
 */
void FOC_Run(FOC_Handle_t *foc)
{
    // [关键修改 1] 如果不是运行状态，直接退出，把总线让给校准程序
    // if (foc->state != FOC_STATE_RUN)
    // {
    //     return;
    // }
    // ==========================================================
    // 1. 电角度计算 (Electrical Angle)
    // ==========================================================
    // @why: 磁场是跟转子走的。我们需要知道转子电磁铁现在的确切位置。
    //       机械角度 * 极对数 = 电角度。
    foc->electrical_angle = (foc->mechanical_angle * (float) foc->pole_pairs * (float) foc->sensor_direction) - foc->
                            zero_offset;

    // 归一化到 0~2PI (虽然sin/cos函数通常能处理越界，但归一化更安全)
    // 这里简化处理，直接求余有点慢，通常用 while 或 if
    // C语言 fmodf 较慢，高性能可以用整数溢出法，这里为了可读性不写优化版本

    // 预先计算正余弦 (G4 有 Cordic 硬件加速，如果追求极致性能可以用 HAL_CORDIC)
    foc->sine = sinf(foc->electrical_angle);
    foc->cosine = cosf(foc->electrical_angle);

    // ==========================================================
    // 2. Clark 变换 (3相 -> 2相静止)
    //    Ia, Ib, Ic  --->  I_alpha, I_beta
    // ==========================================================
    // @why: 三相电流 Ia+Ib+Ic=0，是有冗余的。我们把它投影到 alpha-beta 平面，
    //       变成两个独立的变量，方便计算。
    foc->i_alpha = foc->i_a;
    foc->i_beta = _ONE_OVER_SQRT3 * (foc->i_a + 2.0f * foc->i_b);

    // ==========================================================
    // 3. Park 变换 (2相静止 -> 2相旋转)
    //    I_alpha, I_beta  --->  Id, Iq
    // ==========================================================
    // @why: alpha-beta 电流是正弦波，PID 很难控制正弦波（一直在变）。
    //       我们跟着转子旋转坐标系，这时候电流看起来就是直流量 (DC) 了！
    //       Id: 指向转子磁极的电流 (产生热量，不产生力矩，通常控制为0)
    //       Iq: 垂直转子磁极的电流 (产生推力/力矩)
    foc->i_d = foc->i_alpha * foc->cosine + foc->i_beta * foc->sine;
    foc->i_q = -foc->i_alpha * foc->sine + foc->i_beta * foc->cosine;

    // ==========================================================
    // 4. PID 控制器 (电流闭环)
    //    Id, Iq 误差  --->  Vd, Vq
    // ==========================================================
    // @why: 实际电流和目标电流有差距，PID 算出需要施加多少电压来修正这个差距。
    foc->v_d = PI_Update(&foc->pid_d, foc->id_target, foc->i_d);
    foc->v_q = PI_Update(&foc->pid_q, foc->iq_target, foc->i_q);

    // ==========================================================
    // 5. 反 Park 变换 (2相旋转 -> 2相静止)
    //    Vd, Vq  --->  V_alpha, V_beta
    // ==========================================================
    // @why: 我们算出了旋转坐标系下的电压，但电机定子是不会转的。
    //       所以要把这个电压“投影”回静止的定子坐标系，告诉定子该发什么波。
    foc->v_alpha = foc->v_d * foc->cosine - foc->v_q * foc->sine;
    foc->v_beta = foc->v_d * foc->sine + foc->v_q * foc->cosine;

    // ==========================================================
    // 6. SVPWM 生成 (2相静止 -> 3相占空比)
    //    V_alpha, V_beta  --->  Ta, Tb, Tc
    // ==========================================================
    // @why: 这里的算法有很多种，最简单有效的是“中点钳位法”或“马鞍波生成”。
    //       它比纯正弦波能多利用 15% 的母线电压。

    // 6.1 反 Clark 变换 (算回 Va, Vb, Vc 的各自分量)
    float v_a = foc->v_alpha;
    float v_b = -0.5f * foc->v_alpha + 0.866025f * foc->v_beta;
    float v_c = -0.5f * foc->v_alpha - 0.866025f * foc->v_beta;

    // 6.2 寻找中点电压 (SVPWM 核心技巧)
    // V_neutral = -(max + min) / 2
    float v_max = v_a;
    if (v_b > v_max) v_max = v_b;
    if (v_c > v_max) v_max = v_c;
    float v_min = v_a;
    if (v_b < v_min) v_min = v_b;
    if (v_c < v_min) v_min = v_c;
    float v_offset = -0.5f * (v_max + v_min);

    // 6.3 注入中点电压并归一化为占空比 (0.0 ~ 1.0)
    // 加上 v_offset 后，波形会变成马鞍形
    // Duty = (V_phase + V_offset) / V_bus + 0.5
    // +0.5 是因为电压是正负的，而占空比是 0~1 (0.5对应0V)
    foc->duty_a = (v_a + v_offset) / foc->dc_bus_voltage + 0.5f;
    foc->duty_b = (v_b + v_offset) / foc->dc_bus_voltage + 0.5f;
    foc->duty_c = (v_c + v_offset) / foc->dc_bus_voltage + 0.5f;

    // 6.4 安全限幅
    foc->duty_a = _CONSTRAIN(foc->duty_a, 0.0f, 1.0f);
    foc->duty_b = _CONSTRAIN(foc->duty_b, 0.0f, 1.0f);
    foc->duty_c = _CONSTRAIN(foc->duty_c, 0.0f, 1.0f);
}
