#ifndef AS5048A_H
#define AS5048A_H

#include "main.h"
#include "spi.h"

/* ================= 用户配置 ================= */
// 请根据 CubeMX 设置修改这里的 SPI 句柄
#define AS5048A_SPI_HANDLE    hspi1

// 请修改片选引脚端口和编号
#define AS5048A_CS_PORT       GPIOD
#define AS5048A_CS_PIN        GPIO_PIN_2
/* =========================================== */

/* 寄存器地址 */
#define AS5048A_REG_NOP             0x0000
#define AS5048A_REG_CLEAR_ERROR     0x0001
#define AS5048A_REG_ANGLE           0x3FFF
#define AS5048A_REG_DIAG_AGC        0x3FFD

/* 函数声明 */
void AS5048A_Init(void);
float AS5048A_GetAngle(void);
uint16_t AS5048A_ReadRaw(void);
uint16_t AS5048A_ClearError(void);

#endif
