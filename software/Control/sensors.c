//
// Created by mambo on 2025/12/4.
//
#include "sensors.h"

#include "HCI.h"
#include "adc.h"
#include "as5048a.h"
#include "math.h"
#include "tim.h"
#include "ec/soft_encoder.h"
#include "usart.h"
#include "stdio.h"


turtlefoc_sensor_data_typedef my_sensor_data;
uint32_t adc_regular_dma_buffer[5] = {0};
uint32_t adc_NTC_dma_buffer = 0;
FOC_Handle_t motor1;

float Get_NTC_Temperature(uint32_t adc_raw)
{
    // 1. 安全检查：防止 adc_raw 接近 4096 导致分母为 0
    if (adc_raw > 4090)
        return -99.0f;
    // 2. 直接计算电阻 (利用比例关系，省去算电压的浮点乘法)
    float r_ntc = ((float) adc_raw * 10000.0f) / (4096.0f - (float) adc_raw);
    // 3. 计算开尔文温度 (Beta公式)
    float temp_k = 1.0f / ((1.0f / 298.15f) + (logf(r_ntc / 10000.0f) / 3380.0f));
    // 4. 转摄氏度
    return temp_k - 273.15f;
}

void Get_sensors(void)//只负责提取规则组的数据到结构体
{
    //三相电压
    my_sensor_data.ABC_voltage[0] = (float) adc_regular_dma_buffer[0] * 0.012819406f;
    my_sensor_data.ABC_voltage[1] = (float) adc_regular_dma_buffer[1] * 0.012819406f;
    my_sensor_data.ABC_voltage[2] = (float) adc_regular_dma_buffer[2] * 0.012819406f;
    //总电压
    my_sensor_data.battery = (float) adc_regular_dma_buffer[3] * 0.012819406f;
    //内部温度（近似环境温度）
    my_sensor_data.in_temperature =
        (float) __LL_ADC_CALC_TEMPERATURE(3300, adc_regular_dma_buffer[4], LL_ADC_RESOLUTION_12B);
    //NTC温度 （MOS管附近温度）
    my_sensor_data.ntc_temperature = Get_NTC_Temperature(adc_NTC_dma_buffer);
    //编码器
    my_sensor_data.HCI_encoder = (int16_t) SoftEncoder_GetCount();
}

void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef *hadc)//注入组回调
{
    my_sensor_data.ABC_current[0] = HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_1);//ia
    my_sensor_data.ABC_current[1] = HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_2);//ib
    my_sensor_data.ABC_current[2] = HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_3);//ic
    my_sensor_data.i_bus = HAL_ADCEx_InjectedGetValue(hadc, ADC_INJECTED_RANK_4);//ibus

    AS5048A_Trigger_Update_DMA();

    motor1.i_a = ((float) my_sensor_data.ABC_current[0]) * CURRENT_FACTOR - ADC_OFFSET;
    motor1.i_b = ((float) my_sensor_data.ABC_current[1]) * CURRENT_FACTOR - ADC_OFFSET;
    motor1.i_c = -(motor1.i_a + motor1.i_b);// 基尔霍夫定律 Ia+Ib+Ic=0

    // 3. 更新母线电压 (可选，如果波动大需要实时采)
    motor1.dc_bus_voltage = 12.6f;// 或读取 ADC Vbus

    // 4. 获取角度 (Radians 0 ~ 2PI)
    // 从你的 AS5048 库获取机械角度 (0~360 -> 0~2PI)
    motor1.mechanical_angle = my_sensor_data.Motor_encoder * (3.14159f / 180.0f);

    // 5. [核心] 运行 FOC 运算
    // 设定目标：Id=0 (无弱磁), Iq=0.5A (开环调试或闭环力矩)
    // motor1.id_target = 0.0f;
    // motor1.iq_target = 0.3f;// 设定 0.5A 电流

    FOC_Run(&motor1);

    if (motor1.state == FOC_STATE_RUN)
    {
        uint16_t ccr1 = (uint16_t) (motor1.duty_c * (float) TIM1->ARR);
        uint16_t ccr2 = (uint16_t) (motor1.duty_b * (float) TIM1->ARR);
        uint16_t ccr3 = (uint16_t) (motor1.duty_a * (float) TIM1->ARR);

        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, ccr1);
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, ccr2);
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, ccr3);
    }
}

void sensors_init(void)
{
    // ADC初始化
    HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);// 单端输入校准
    HAL_ADCEx_Calibration_Start(&hadc2, ADC_SINGLE_ENDED);// 单端输入校准
    // ADC开始采样
    HAL_TIM_Base_Start(&htim2);//100hz采样触发定时器
    HAL_ADC_Start_DMA(&hadc1, adc_regular_dma_buffer, 5);//规则组 va vb vc vbus st_tep
    HAL_ADC_Start_DMA(&hadc2, &adc_NTC_dma_buffer, 1);//规则组 ntc
    HAL_ADCEx_InjectedStart_IT(&hadc1);//注入组（ia ib ic ibus）
    SoftEncoder_Init();
    FOC_Init(&motor1, 11, 3.0f, 0.0f);
}