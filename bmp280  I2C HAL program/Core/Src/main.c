/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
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
I2C_HandleTypeDef hi2c1;
I2C_HandleTypeDef hi2c2;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_I2C2_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  uint8_t config = 0x27;

  HAL_I2C_Mem_Write(&hi2c1,
                  0x76<<1,
                  0xF4,
                  I2C_MEMADD_SIZE_8BIT,
                  &config,
                  1,
                  1000);
uint16_t DevAddress = 0x76<<1;
uint8_t check = 0;
uint8_t send = 0;
uint8_t temperature_data[3] = {0};
uint8_t pressure_data[3] = {0};
uint8_t temp_msg[50] = {0};
uint8_t press_msg[50] = {0};
int32_t adc_T;
int32_t adc_P;
// callibaration//
//calibaration registers check //
uint8_t buf[70] = {0};
//
uint8_t calib_data[24] = {0};
uint16_t dig_T1;
int16_t dig_T2, dig_T3;
uint16_t dig_P1;
int16_t dig_P2, dig_P3, dig_P4;
int16_t dig_P5, dig_P6, dig_P7;
int16_t dig_P8, dig_P9;
int32_t var1_t, var2_t;
int32_t t_fine;
int32_t temperature_x100;
int32_t temp[50] = {0};
int64_t var1_p,var2_p;
int64_t p;
int64_t press[50] = {0};
int64_t alt[50] = {0};
/// callibaration processes from here for callibaration we have seperate registers on sensor///
if(HAL_I2C_Mem_Read(&hi2c1, DevAddress, 0x88, I2C_MEMADD_SIZE_8BIT, calib_data, 24, 1000) == HAL_OK)
{
  dig_T1 = (uint16_t)(calib_data[1] << 8 | calib_data[0]);
  dig_T2 = (int16_t)(calib_data[3] << 8 | calib_data[2]);
  dig_T3 = (int16_t)(calib_data[5] << 8 | calib_data[4]);
  dig_P1 = (uint16_t)((calib_data[7] << 8) | calib_data[6]); 
  dig_P2 = (int16_t)((calib_data[9] << 8) | calib_data[8]);
  dig_P3 = (int16_t)((calib_data[11] << 8) | calib_data[10]);
  dig_P4 = (int16_t)((calib_data[13] << 8) | calib_data[12]);
  dig_P5 = (int16_t)((calib_data[15] << 8) | calib_data[14]);
  dig_P6 = (int16_t)((calib_data[17] << 8) | calib_data[16]);
  dig_P7 = (int16_t)((calib_data[19] << 8) | calib_data[18]);
  dig_P8 = (int16_t)((calib_data[21] << 8) | calib_data[20]);
  dig_P9 = (int16_t)((calib_data[23] << 8) | calib_data[22]); 
}
else{
  HAL_UART_Transmit(&huart1, (uint8_t *)"sensor is not ready\r\n", 21, 1000);
}
/* USER CODE END 2 */

/* Infinite loop */
while (1)
{
  /* USER CODE BEGIN 3 */
  check = HAL_I2C_IsDeviceReady(&hi2c1,DevAddress, 3, 1000);
  if(check ==HAL_OK)
  {
    HAL_UART_Transmit(&huart1, (uint8_t *)"Device is ready\r\n", 17, 1000);
    snprintf((char *)buf, sizeof(buf), "T1=%u T2=%d T3=%d P1=%u P2=%d P3=%d\r\n",
         dig_T1, dig_T2, dig_T3, dig_P1, dig_P2, dig_P3);
    HAL_UART_Transmit(&huart1, (uint8_t*)buf, strlen((char *)buf), 1000);
    send =1;
  }
  else
  {
    HAL_UART_Transmit(&huart1, (uint8_t *)"Device is not ready\r\n", 21, 1000);
  }
  if(send == 1)
  {
    HAL_I2C_Mem_Read(&hi2c1, DevAddress, 0xFA, I2C_MEMADD_SIZE_8BIT, temperature_data, 3, 1000);
    adc_T = ((uint32_t)temperature_data[0] << 12)|((uint32_t)temperature_data[1] << 4)|(temperature_data[2] >> 4);
    //// temperature data is read from 3 register is adc_T///
    HAL_I2C_Mem_Read(&hi2c1, DevAddress, 0xF7, I2C_MEMADD_SIZE_8BIT, pressure_data, 3, 1000);
    adc_P = ((uint32_t)pressure_data[0] << 12)|((uint32_t)pressure_data[1] << 4)|(pressure_data[2] >> 4);
    //// pressure data is read from register is adc_P///
    snprintf((char *)temp_msg, sizeof(temp_msg),"temperature Raw byte: 0x%05lX\r\n",(uint32_t)adc_T);
    snprintf((char *)press_msg, sizeof(press_msg),"pressure Raw byte: 0x%05lX\r\n",(uint32_t)adc_P);
    HAL_UART_Transmit(&huart1, (uint8_t *)temp_msg, strlen((char *)temp_msg), 1000);
    HAL_UART_Transmit(&huart1, (uint8_t *)press_msg, strlen((char *)press_msg), 1000); 
      // callibaration processes of temperature from datasheet//
      var1_t = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
      var2_t = (((((adc_T >> 4) - ((int32_t)dig_T1)) * ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12) * ((int32_t)dig_T3)) >> 14;
      t_fine = var1_t + var2_t;
      temperature_x100 = ((t_fine * 5 + 128) >> 8);
      /// temperature_x100 is the temperature output form calibration process///
      snprintf((char *)temp, sizeof(temp), "Temperature: %ld.%02ld C\r\n",
         (long)(temperature_x100 / 100),
         (long)(temperature_x100 % 100));
      HAL_UART_Transmit(&huart1, (uint8_t *)temp, strlen((char *)temp), 1000);
      //printing callibaration output temperature value through the uart//
      // callibaration processes of pressure from datasheet//
      var1_p = (t_fine) - 128000;
      var2_p = var1_p * var1_p *  (int64_t)dig_P6;
      var2_p = var2_p + ((var1_p *  (int64_t)dig_P5) << 17);
      var2_p = var2_p + (( (int64_t)dig_P4) << 35);   
      var1_p = ((var1_p * var1_p *  (int64_t)dig_P3) >> 8) + ((var1_p * (int64_t)dig_P2) << 12);
      var1_p = (((((int64_t)1) << 47) + var1_p)) * ((int64_t)dig_P1) >> 33;
      if (var1_p == 0)
      {
        snprintf((char *)press, sizeof(press), "Pressure calc error\r\n");
        HAL_UART_Transmit(&huart1, (uint8_t *)press, strlen((char *)press), 1000);
      }
      else
      {
        p = 1048576 - (int64_t)adc_P;
        p = (((p << 31) - var2_p) * 3125) / var1_p;
        var1_p = ((int64_t)(dig_P9)*(p >> 13)*(p >> 13)) >> 25;
        var2_p = ((int64_t)(dig_P8) * p) >> 19;
        p = ((p + var1_p + var2_p) >> 8) + ((int64_t)(dig_P7) << 4);
        uint32_t p_pa = (uint32_t)(p >> 8);
        snprintf((char *)press, sizeof(press), "Pressure: %lu Pa (%lu.%02lu hPa)\r\n",
        (unsigned long)p_pa,
        (unsigned long)(p_pa / 100),
        (unsigned long)(p_pa % 100));
        HAL_UART_Transmit(&huart1, (uint8_t *)press, strlen((char *)press), 1000);
        /// altitude calaulation ///
        int64_t altitude = (int64_t)(44330.0 * (1.0 - pow((double)p_pa / 101325.0, 1.0 / 5.255)));
        snprintf((char *)alt, sizeof(alt),"altitude value: %ld m\r\n",(long)altitude);
        HAL_UART_Transmit(&huart1, (uint8_t *)alt, strlen((char *)alt), 1000);
        HAL_Delay(1000);
      }
  }
}
/* USER CODE END 3 */
}
/*
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
  while (1)
  {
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
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
