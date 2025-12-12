#include "as5048a.h"
#include "sensors.h"

extern SPI_HandleTypeDef hspi1;// 假设用的是 SPI1，请根据实际修改
#define AS5048A_SPI_HANDLE hspi1

/* 全局变量定义 */
volatile uint16_t AS5048A_Raw_Data = 0;

/* DMA 缓冲区 */
// 发送缓冲区：每次都发 Read Angle 命令 (0x3FFF | 0x4000 | Parity) -> 0xFFFF
// 0x3FFF是地址，第14位是读(1)，所以是0x7FFF。
// 0x7FFF有15个1，偶校验需要补1个1，所以是0xFFFF。
static uint16_t spi_tx_buf = 0xFFFF;
static uint16_t spi_rx_buf = 0;

/* 内部辅助：奇偶校验计算 */
static uint8_t CalcEvenParity(uint16_t value)
{
    uint8_t cnt = 0;
    for (uint8_t i = 0; i < 15; i++)
    {
        if (value & (0x1 << i))
            cnt++;
    }
    return (cnt & 0x1);
}

/**
 * @brief 触发一次 DMA 读取 (非阻塞)
 * @note  建议放在定时器中断或 FOC 循环的开头调用
 */
void AS5048A_Trigger_Update_DMA(void)
{
    // 1. 拉低片选，开始通信
    HAL_GPIO_WritePin(AS5048A_CS_PORT, AS5048A_CS_PIN, GPIO_PIN_RESET);

    // 2. 启动 DMA 传输 (16位)
    // 这里的 buffer 必须强转为 uint8_t*，且 Size 填 1 (因为 HAL 库在 16bit 模式下 Size 代表次数)
    HAL_SPI_TransmitReceive_DMA(&AS5048A_SPI_HANDLE, (uint8_t *) &spi_tx_buf, (uint8_t *) &spi_rx_buf, 1);
}

/**
 * @brief SPI DMA 传输完成回调函数
 * @note  需要将此代码放在 main.c 的回调中，或者确保 HAL 库能链接到这里
 */
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    // 检查是否是 AS5048A 的 SPI 接口
    if (hspi->Instance == AS5048A_SPI_HANDLE.Instance)
    {
        // 1. 拉高片选，结束通信
        HAL_GPIO_WritePin(AS5048A_CS_PORT, AS5048A_CS_PIN, GPIO_PIN_SET);

        // 2. 处理接收到的数据
        uint16_t raw_data = spi_rx_buf;

        // 3. 校验检查 (Bit 15 是偶校验位)
        uint8_t parity_received = (raw_data >> 15) & 0x01;
        uint8_t parity_calculated = CalcEvenParity(raw_data & 0x7FFF);

        if (parity_received == parity_calculated)
        {
            // 4. 检查错误标志 (Bit 14)
            if ((raw_data & (1 << 14)) == 0)// Bit 14 为 0 表示没有错误
            {
                // 5. 提取低 14 位角度数据
                AS5048A_Raw_Data = raw_data & 0x3FFF;
                // 6. 转换为浮点角度 (0~360度 或 弧度)
                // 360 / 16384 = 0.02197265625
                my_sensor_data.Motor_encoder = ((float) AS5048A_Raw_Data * 0.02197265625f);
            }
            else
            {
                // 读到了错误位，下次传输会返回错误寄存器内容
                // 可以在这里置一个全局 Error Flag
            }
        }
    }
}