/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "cordic.h"
#include "dac.h"
#include "dma.h"
#include "fdcan.h"
#include "opamp.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "usb_device.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
// #include "beep/beep.h"
// #include "delay.h"
// #include "lcd/lcd.h"
// #include "rgb/rgb.h"
//
// #include "bsp_can.h"
// #include "pid.h"
// #include "usbd_cdc_if.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
// volatile PID_TypeDef motor_pid[4];

char str[40];
int user_main(void);

// struct button_obj_t button[5];
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_FDCAN1_Init();
  MX_SPI1_Init();
  MX_TIM1_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_DAC3_Init();
  MX_OPAMP3_Init();
  MX_TIM8_Init();
  MX_USART1_UART_Init();
  MX_USART3_UART_Init();
  MX_TIM3_Init();
  MX_USB_Device_Init();
  MX_SPI3_Init();
  MX_CORDIC_Init();
  MX_TIM16_Init();
  MX_TIM17_Init();
  MX_TIM15_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */

  user_main();

  /***************测试代码****************/
  // HAL_Delay(500); //等待PC端识别完虚拟串口插拔
  // RGB_SetColor(RGB_BLACK);
  //
  //
  // usb_printf("dac3&opamp3 started.\r\n");
  //

  //
  // sprintf(str, "hello,world\r\n");
  // //HAL_UART_Transmit(&huart1,(unsigned char*)str,strlen(str),0xffff);
  // HAL_UART_Transmit(&huart3, (unsigned char*)str, strlen(str), 0xff);

  // RGB_SetColor(RGB_WHITE);
  // HAL_ADC_Start(&hadc1);
  // HAL_ADC_PollForConversion(&hadc1, 100);
  // float battery_val = ((float)HAL_ADC_GetValue(&hadc1) / 256.0f);
  // char tmp_str[20];
  // sprintf(tmp_str, "Battery: %.2f", battery_val);
  // LCD_ShowString(0, 25, tmp_str, BLACK, WHITE, 24, 0);
  /**测试：数据结构**/
  //     uint16_t tmp=0x0100;
  //     uint8_t data[2];
  //     data[0] = (uint8_t)(tmp>>8 & 0xff);
  //     data[1] = (uint8_t)(tmp & 0xff);
  //     HAL_UART_Transmit(&huart3,data,2,0xff);
  /***************测试结束****************/

  // static uint8_t btn1_event_val;
  //
  // for (int i = 0; i < 5; i++) {
  //   button_init(&button[i], read_button_pin, 0, i, NULL, 0);
  //   button_start(&button[i]);
  // }
  // HAL_TIM_Base_Start_IT(&htim16);
  // usb_printf("button started.\r\n");
  //
  // FDCAN1_Config();

  // for (int i = 0; i < 4; i++)
  // {
  //   pid_init(&motor_pid[i]);
  //   motor_pid[i].f_param_init(&motor_pid[i], PID_Speed, 16384, 5000, 10, 0,
  //   8000, 0, 1.5, 0.10, 0);
  // }
  // motor_pid[3].target = 100;
  // motor_pid[2].target = 500;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  // while (1) {
  //   HAL_ADC_Start(&hadc1);
  //   HAL_ADC_PollForConversion(&hadc1, 100);
  //   float battery_val = ((float)HAL_ADC_GetValue(&hadc1) * 0.0128993644068f);
  //   char tmp_str[20];
  //   sprintf(tmp_str, "Battery: %.2f", battery_val);
  //   LCD_ShowString(0, 25, tmp_str, BLACK, WHITE, 24, 0);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  //   //       CDC_Transmit_FS((uint8_t*)"Hello\r",6);
  //   //
  //   delay_ms(10);
  //   //     for(int i=0;i<5;i++){
  //   //          if(btn1_event_val != get_button_key_value(&button[i])) {
  //   //               btn1_event_val = get_button_key_value(&button[i]);
  //   //
  //   //               if(btn1_event_val == SINGLE_CLICK_KV) {
  //   //               //do something
  //   //                    //CDC_Transmit_FS((uint8_t*)"Hello\r",6);
  //   //                    usb_printf("Key%d single\r\n",i);
  //   //               } else if(btn1_event_val == DOUBLE_CLICK_KV) {
  //   //               //do something
  //   //                    usb_printf("Key%d double\r\n",i);
  //   //               } else if(btn1_event_val ==
  //   //               SINGLE_CLICK_THEN_LONG_PRESS_KV) {
  //   //               //do something
  //   //                    usb_printf("Key%d single then long\r\n",i);
  //   //               }
  //   //             }
  //   //     }
  //
  //   // for (int i = 0; i < 4; i++)
  //   // {
  //   //   motor_pid[i].f_cal_pid(&motor_pid[i], moto_chassis[i].speed_rpm);
  //   //   //速度环pid计算 set_moto_current(&hfdcan1, motor_pid[0].output,
  //   //   motor_pid[1].output, motor_pid[2].output,
  //   //                    motor_pid[3].output); //电机速度环pid输出
  //   // }
  //   //          sprintf(str,"angle:%d",moto_chassis[2].angle);
  //   //     LCD_ShowString(0,80,(uint8_t*)str,BLACK,WHITE,16,0);
  // }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV6;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1) {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line
     number, ex: printf("Wrong parameters value: file %s on line %d\r\n", file,
     line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
