#include "beep.h"

void BuzzerStart(void)
{
     HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_3);
}

void BuzzerStop(void)
{
     HAL_TIM_PWM_Stop(&htim3,TIM_CHANNEL_3);
}

void BuzzerQuiet(void)
{
     __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
}

void BuzzerPlay(uint16_t frq)
{
     uint32_t arr;
     if ((frq < 120) || (frq > 20000))
     {
          BuzzerQuiet();
     }
     else
     {
          arr = (1000000 / frq) - 1;
          __HAL_TIM_SetAutoreload(&htim3, (uint16_t)arr);
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, arr/100);
     }
}

void StartMusic(void)
{
     BuzzerPlay(LC);
     BuzzerStart();
     delay_ms(300);
     BuzzerPlay(LD);
     delay_ms(300);
     BuzzerPlay(LG);
     delay_ms(500);
     BuzzerStop();
}

