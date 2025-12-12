#ifndef __SOFT_ENCODER_H
#define __SOFT_ENCODER_H

#include "main.h"

// --- 配置 ---
// 1. 这里的引脚请根据你的实际电路修改
#define ENC_PORT_A   GPIOA
#define ENC_PIN_A    GPIO_PIN_5
#define ENC_PORT_B   GPIOA
#define ENC_PIN_B    GPIO_PIN_6

#define ENC_MAX 250

// 2. 灵敏度/倍速设置
// 1: 1个脉冲加1 (最精细)
// 2: 1个脉冲加2
// 4: 1个脉冲加4 (适合想转得快一点)
#define ENC_SPEED_X  1

// --- API ---
void SoftEncoder_Init(void);

// [核心] 必须放在 1ms 定时器或 SysTick 中调用
void SoftEncoder_Scan_1ms(void);

// 获取增量 (获取后自动清零)
int16_t SoftEncoder_GetDelta(void);

// 获取总计数值
int32_t SoftEncoder_GetCount(void);

#endif