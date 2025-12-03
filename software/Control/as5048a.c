#include "as5048a.h"

extern SPI_HandleTypeDef AS5048A_SPI_HANDLE;

/* 软件计算偶校验位 (极快) */
static uint8_t CalcEvenParity(uint16_t value)
{
    uint8_t cnt = 0;
    for (uint8_t i = 0; i < 15; i++)
    {
        if (value & (0x1 << i)) cnt++;
    }
    return (cnt & 0x1);
}

/* 底层 SPI 16位传输 */
static uint16_t SPI_Transfer16(uint16_t tx_data)
{
    uint16_t rx_data = 0;

    // 1. 计算并填入 Bit 15 校验位
    if (CalcEvenParity(tx_data))
    {
        tx_data |= (1U << 15);
    }
    else
    {
        tx_data &= ~(1U << 15);
    }

    // 2. 拉低片选
    HAL_GPIO_WritePin(AS5048A_CS_PORT, AS5048A_CS_PIN, GPIO_PIN_RESET);

    // 3. 硬件 SPI 传输 (16位)
    HAL_SPI_TransmitReceive(&AS5048A_SPI_HANDLE, (uint8_t*)&tx_data, (uint8_t*)&rx_data, 1, 10);

    // 4. 拉高片选
    HAL_GPIO_WritePin(AS5048A_CS_PORT, AS5048A_CS_PIN, GPIO_PIN_SET);

    return (rx_data & 0x3FFF); // 返回低14位数据
}

/* --- API 实现 --- */

void AS5048A_Init(void)
{
    HAL_GPIO_WritePin(AS5048A_CS_PORT, AS5048A_CS_PIN, GPIO_PIN_SET);
    AS5048A_ClearError();
}

uint16_t AS5048A_ReadRaw(void)
{
    // 读操作需要两个周期: 1.发送读命令 2.发送NOP拿数据
    SPI_Transfer16(AS5048A_REG_ANGLE | (1U << 14));
    return SPI_Transfer16(AS5048A_REG_NOP);
}

float AS5048A_GetAngle(void)
{
    uint16_t raw = AS5048A_ReadRaw();
    return (float)raw * 0.02197265625;
}

uint16_t AS5048A_ClearError(void)
{
    SPI_Transfer16(AS5048A_REG_CLEAR_ERROR | (1U << 14));
    return SPI_Transfer16(AS5048A_REG_NOP);
}
