#ifndef BLDC_DRIVER_H
#define BLDC_DRIVER_H

#include "main.h"
#include "tim.h" // 包含 CubeMX 生成的 tim.h

/* ================= 用户配置 ================= */
// 定义使用的定时器句柄
#define BLDC_TIM_HANDLE     htim1

// 定义 PWM 满占空比对应的值 (即 CubeMX 里的 Counter Period / ARR)
#define BLDC_MAX_PWM        900
/* =========================================== */

/**
 * @brief 初始化电机驱动 (开启定时器主输出)
 */
void BLDC_Init(void);

/**
 * @brief 停止电机 (所有 MOS 关断)
 */
void BLDC_Stop(void);

/**
 * @brief 设置六步换相
 * @param step 换相步骤 (0-5), 对应霍尔传感器的 6 个状态
 * @param duty PWM占空比 (0 ~ BLDC_MAX_PWM)
 */
void BLDC_SetStep(uint8_t step, uint16_t duty);

#endif
