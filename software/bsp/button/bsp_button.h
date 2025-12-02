#ifndef __BSP_BUTTON_H__
#define __BSP_BUTTON_H__
#include "embedded_button.h"
#include "gpio.h"
#include "tim.h"

uint8_t read_button_pin(uint8_t button_id);

#endif
