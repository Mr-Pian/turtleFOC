#include "rgb.h"

void RGB_Start(void){
     HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_1);
     HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_2);
     HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_3);
}
void RGB_Stop(void){
     HAL_TIM_PWM_Stop(&htim8,TIM_CHANNEL_1);
     HAL_TIM_PWM_Stop(&htim8,TIM_CHANNEL_2);
     HAL_TIM_PWM_Stop(&htim8,TIM_CHANNEL_3);
}
void RGB_SetColor(uint32_t color){
     uint16_t r,g,b;
     r = ((color>>16)&0xff);
     g = ((color>>8)&0xff);
     b = (color&0xff);
     __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_1,g*3);
     __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_2,r*3);
     __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_3,b*3);
     
}
