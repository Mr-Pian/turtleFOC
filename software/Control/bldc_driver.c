#include "bldc_driver.h"

extern TIM_HandleTypeDef BLDC_TIM_HANDLE;

// 辅助宏：设置比较值 (占空比)
#define SET_PWM(channel, value)  __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, channel, value)

void BLDC_Init(void)
{
    // 停止所有输出
    BLDC_Stop();
    __HAL_TIM_MOE_ENABLE(&BLDC_TIM_HANDLE);
    // 开启定时器的主输出 (MOE位)，对于高级定时器 TIM1/TIM8 必须开启
    HAL_TIMEx_PWMN_Start(&BLDC_TIM_HANDLE, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Start(&BLDC_TIM_HANDLE, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Start(&BLDC_TIM_HANDLE, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&BLDC_TIM_HANDLE, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&BLDC_TIM_HANDLE, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&BLDC_TIM_HANDLE, TIM_CHANNEL_3);
}

void BLDC_Stop(void)
{
    // 将所有通道占空比设为 0 (关断所有 MOS 管)
    SET_PWM(TIM_CHANNEL_1, 0);
    SET_PWM(TIM_CHANNEL_2, 0);
    SET_PWM(TIM_CHANNEL_3, 0);
    SET_PWM(TIM_CHANNEL_1, 0);// 注意：HAL库中 CH1N 的比较寄存器通常共用 CH1 的CCR
    // 但如果在独立模式下需要分别处理。
    // 在六步换相中，最简单的全关方法是直接把所有CCR设为0

    // 这里的逻辑有点特殊：STM32 CHx 和 CHxN 共用一个 CCR 寄存器。
    // 所以要在六步换相中独立控制 CHx 和 CHxN，
    // 我们通常使用 CCER 寄存器来 启用/禁用 通道，而不是只改占空比。

    // 强制关闭所有通道输出
    // BLDC_TIM_HANDLE.Instance->CCER &= ~(TIM_CCER_CC1E | TIM_CCER_CC1NE |
    //                                     TIM_CCER_CC2E | TIM_CCER_CC2NE |
    //                                     TIM_CCER_CC3E | TIM_CCER_CC3NE);
    HAL_TIM_PWM_Stop(&BLDC_TIM_HANDLE, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&BLDC_TIM_HANDLE, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&BLDC_TIM_HANDLE, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&BLDC_TIM_HANDLE, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&BLDC_TIM_HANDLE, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&BLDC_TIM_HANDLE, TIM_CHANNEL_3);
}

/**
 * @brief 六步换相表实现
 * 策略：上桥 PWM 调制，下桥 GPIO 导通 (或 100% PWM)
 */
void BLDC_SetStep(uint8_t step, uint16_t duty)
{
    // 1. 先关闭所有通道输出 (清除 CCER 对应的 Enable 位)
    // 这一步很重要，防止换相瞬间上下桥直通，也为了清除上一步的状态
    BLDC_TIM_HANDLE.Instance->CCER &= ~(TIM_CCER_CC1E | TIM_CCER_CC1NE |
                                        TIM_CCER_CC2E | TIM_CCER_CC2NE |
                                        TIM_CCER_CC3E | TIM_CCER_CC3NE);

    // 2. 准备 CCR 值
    // 上桥用 duty 调速，下桥用 Full PWM (常开)
    // 注意：STM32 TIM1 中，CH1 和 CH1N 共用 CCR1。
    // 如果要 上桥PWM + 下桥ON，不能简单设置 CCR。
    // 必须：上桥 Enable + CCR=duty；下桥 Enable + CCR=Full 是冲突的。
    //
    // *** 修正方案 ***
    // 六步换相的标准做法是：
    // 上桥：开启 CCxE，设置 CCRx = duty
    // 下桥：开启 CCxNE，设置 CCRx = 0 (如果是互补PWM模式且极性反转) 或者
    // 简单粗暴法：切换到 "软件控制模式" (MOE)，但这太复杂。
    //
    // 最通用的 HAL 库六步换相做法是：
    // 将 TIM1 配置为 PWM Mode 1。
    //
    // 下面的 switch 逻辑：
    // 上桥开启：TIM_CCER_CCxE
    // 下桥开启：TIM_CCER_CCxNE
    //
    // 关于占空比冲突问题：
    // 在六步换相中，同一相的上下桥绝不会同时导通。
    // 所以：
    // - 当需要 U相上桥 PWM 时：设置 CCR1 = duty，开启 CH1 (关闭 CH1N)
    // - 当需要 U相下桥 ON 时： 设置 CCR1 = Max (或者配置极性)，开启 CH1N (关闭 CH1)
    //
    // 这种方法最简单有效。

    uint16_t full_duty = BLDC_MAX_PWM + 1;// 确保 100% 导通

    switch (step)
    {
        case 0: // Step 1: AB (U+ V-) -> U上PWM, V下ON
            // U相: 设置占空比，开启 CH1
            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_1, duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC1E;

            // V相: 设置 100% 占空比(让下桥常开)，开启 CH2N
            // 注意：因为是PWM模式1，CCR>CNT时输出高。用于CH2N时，如果CH2N极性是High有效，则输出高。
            // 这里有个坑：如果设置CCR2=Max，那么CH2也会是高。但我们只开启CC2NE，不开启CC2E。
            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_2, full_duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC2NE;
            break;

        case 1: // Step 2: AC (U+ W-) -> U上PWM, W下ON
            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_1, duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC1E;

            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_3, full_duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC3NE;
            break;

        case 2: // Step 3: BC (V+ W-) -> V上PWM, W下ON
            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_2, duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC2E;

            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_3, full_duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC3NE;
            break;

        case 3: // Step 4: BA (V+ U-) -> V上PWM, U下ON
            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_2, duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC2E;

            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_1, full_duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC1NE;
            break;

        case 4: // Step 5: CA (W+ U-) -> W上PWM, U下ON
            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_3, duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC3E;

            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_1, full_duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC1NE;
            break;

        case 5: // Step 6: CB (W+ V-) -> W上PWM, V下ON
            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_3, duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC3E;

            __HAL_TIM_SET_COMPARE(&BLDC_TIM_HANDLE, TIM_CHANNEL_2, full_duty);
            BLDC_TIM_HANDLE.Instance->CCER |= TIM_CCER_CC2NE;
            break;

        default:
            BLDC_Stop();
            break;
    }
}
