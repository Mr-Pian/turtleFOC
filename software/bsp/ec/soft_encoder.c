#include "soft_encoder.h"

// --- 内部变量 ---
static uint8_t old_state = 0;
static int32_t counter = 0;
static int16_t delta = 0;

// 初始化 GPIO (如果 CubeMX 没配，这里强制配一下，防止漏配)
void SoftEncoder_Init(void)
{
    // 假设 CubeMX 已经配置了 GPIO 为 Input 模式
    // 并且设置了 Pull-up (非常重要！除非板子上有电阻)

    // 读取初始状态
    uint8_t a = HAL_GPIO_ReadPin(ENC_PORT_A, ENC_PIN_A);
    uint8_t b = HAL_GPIO_ReadPin(ENC_PORT_B, ENC_PIN_B);
    old_state = (a << 1) | b;
}

/**
 * @brief 核心扫描函数 (请每 1ms 调用一次)
 * @note  原理：比较当前电平和 1ms 前的电平
 */
void SoftEncoder_Scan_1ms(void)
{
    uint8_t a = HAL_GPIO_ReadPin(ENC_PORT_A, ENC_PIN_A);
    uint8_t b = HAL_GPIO_ReadPin(ENC_PORT_B, ENC_PIN_B);
    uint8_t now_state = (a << 1) | b;

    // 如果状态没变，直接退出 (节省 CPU)
    if (now_state == old_state) return;

    // --- 状态机逻辑 ---
    // 正交编码器规律：
    // 顺时针: 00>01>11>10>00
    // 逆时针: 00>10>11>01>00
    // 利用异或运算判断变化

    int8_t change = 0;

    // 状态表法 (比 if-else 更快且覆盖全面)
    // 索引 = (Old << 2) | New
    // 0:无, 1:右, -1:左, 2:双步(错误/过快)
    static const int8_t table[16] = {
        0, 1, -1, 0,// Old 00 -> New 00, 01, 10, 11
        -1, 0, 0, 1,// Old 01 -> New 00, 01, 10, 11
        1, 0, 0, -1,// Old 10 -> New 00, 01, 10, 11
        0, -1, 1, 0// Old 11 -> New 00, 01, 10, 11
    };

    uint8_t index = (old_state << 2) | now_state;
    change = table[index];

    // 如果转太快出现 00->11 (中间跳过了)，table返回0
    // 我们可以做一个容错：如果在快速旋转中，可以认为这是连续同向的 2 步
    // 但通常 1ms 轮询足够快，不太会发生这种情况。

    if (change != 0)
    {
        counter += (change * ENC_SPEED_X);
        delta += (change * ENC_SPEED_X);
        if (counter >= ENC_MAX) counter = ENC_MAX;
        if ((int16_t) counter <= -ENC_MAX) counter = -ENC_MAX;
    }

    old_state = now_state;
}

int16_t SoftEncoder_GetDelta(void)
{
    int16_t d = delta;
    delta = 0;
    // 很多 EC11 一个格会有 2 次或 4 次跳变
    // 为了手感，这里可以除以 2 (根据实际手感调整)
    // return d / 2;

    return d;
}

int32_t SoftEncoder_GetCount(void)
{
    return counter;
}