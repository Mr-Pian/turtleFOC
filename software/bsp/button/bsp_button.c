#include "bsp_button.h"


uint8_t read_button_pin(uint8_t button_id)
{
    // you can share the GPIO read function with multiple Buttons
    switch(button_id)
    {
        case 0:
            return HAL_GPIO_ReadPin(EC_SW_GPIO_Port,EC_SW_Pin);
            break;
        case 1:
            return HAL_GPIO_ReadPin(KEY1_GPIO_Port,KEY1_Pin);
            break;
        case 2:
            return HAL_GPIO_ReadPin(KEY2_GPIO_Port,KEY2_Pin);
            break;
        case 3:
            return HAL_GPIO_ReadPin(KEY3_GPIO_Port,KEY3_Pin);
            break;
        case 4:
            return HAL_GPIO_ReadPin(KEY4_GPIO_Port,KEY4_Pin);
            break;

        default:
            return 0;
            break;
    }

    return 0;
}
