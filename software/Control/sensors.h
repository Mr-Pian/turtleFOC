//
// Created by mambo on 2025/12/4.
//

#ifndef TURTLEFOC_SENSORS_H
#define TURTLEFOC_SENSORS_H
#include "main.h"
#include "foc.h"

typedef struct
{
    float in_temperature;
    float ntc_temperature;
    float battery;
    uint32_t ABC_current[3];//电流不是原始值，方便快速使用
    uint32_t i_bus;
    float ABC_voltage[3];
    float Motor_encoder;
    int16_t HCI_encoder;
} turtlefoc_sensor_data_typedef;

float Get_NTC_Temperature(uint32_t adc_raw);
void sensors_init(void);
void Get_sensors(void);


extern turtlefoc_sensor_data_typedef my_sensor_data;
extern uint32_t adc_regular_dma_buffer[5];
extern FOC_Handle_t motor1;

#endif//TURTLEFOC_SENSORS_H
