#ifndef AS5048A_H
#define AS5048A_H

#include "main.h"// 确保包含 HAL 库

// ... 你之前的寄存器定义保持不变 ...
#define AS5048A_REG_ANGLE 0x3FFF
#define AS5048A_REG_NOP 0x0000
#define AS5048A_REG_CLEAR_ERROR 0x0001

// 定义 CS 引脚 (根据你的实际情况修改)
#define AS5048A_CS_PORT GPIOD
#define AS5048A_CS_PIN GPIO_PIN_2

// 全局变量，存储最新的角度数据
extern volatile uint16_t AS5048A_Raw_Data;

// 函数原型
void AS5048A_Trigger_Update_DMA(void);// 新增：DMA触发函数

#endif