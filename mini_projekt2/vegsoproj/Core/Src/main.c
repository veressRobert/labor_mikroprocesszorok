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
#include "adc.h"
#include "i2c.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "OLED.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define PADDLE_WIDTH   2
#define PADDLE_HEIGHT  16
#define BALL_SIZE      4
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile int16_t ball_x = 64;
volatile int16_t ball_y = 32;
volatile int16_t vel_x = 1;
volatile int16_t vel_y = 1;
volatile uint8_t p1_y = 24;
volatile uint8_t p2_y = 24;
volatile uint8_t running = 0;
volatile uint16_t led_timer = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static uint32_t Read_ADC_Channel(uint32_t channel);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static uint32_t Read_ADC_Channel(uint32_t channel)
{
  ADC_ChannelConfTypeDef sConfig = {0};
  sConfig.Channel = channel;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_56CYCLES;
  HAL_ADC_ConfigChannel(&hadc1, &sConfig);
  HAL_ADC_Start(&hadc1);
  HAL_ADC_PollForConversion(&hadc1, 10);
  uint32_t val = HAL_ADC_GetValue(&hadc1);
  HAL_ADC_Stop(&hadc1);
  return val;
}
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
  MX_ADC1_Init();
  MX_I2C2_Init();
  MX_TIM2_Init();

	OLED_Init();
	HAL_TIM_Base_Start_IT(&htim2);

	uint8_t prev_btn = GPIO_PIN_RESET;
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
    {
      uint8_t curr_btn = HAL_GPIO_ReadPin(START_BTN_GPIO_Port, START_BTN_Pin);
      if (prev_btn == GPIO_PIN_RESET && curr_btn == GPIO_PIN_SET)
      {
        running ^= 1;
        HAL_Delay(50);
      }
      prev_btn = curr_btn;

      uint32_t adc_p1 = Read_ADC_Channel(ADC_CHANNEL_10);
      uint32_t adc_p2 = Read_ADC_Channel(ADC_CHANNEL_3);

      p1_y = (uint8_t)((adc_p1 * (SCREEN_HEIGHT - PADDLE_HEIGHT)) / 4095);
      p2_y = (uint8_t)((adc_p2 * (SCREEN_HEIGHT - PADDLE_HEIGHT)) / 4095);

      OLED_Fill(BLACK);
      OLED_DrawRectangle(4, p1_y, 4 + PADDLE_WIDTH, p1_y + PADDLE_HEIGHT - 1, WHITE);
      OLED_DrawRectangle(SCREEN_WIDTH - 4 - PADDLE_WIDTH, p2_y, SCREEN_WIDTH - 4, p2_y + PADDLE_HEIGHT - 1, WHITE);
      OLED_DrawRectangle((uint8_t)ball_x, (uint8_t)ball_y, (uint8_t)(ball_x + BALL_SIZE - 1), (uint8_t)(ball_y + BALL_SIZE - 1), WHITE);
      OLED_UpdateScreen();
  /* USER CODE END 3 */
    }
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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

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

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2)
  {
    if (led_timer > 0)
    {
      led_timer--;
      if (led_timer == 0)
      {
        HAL_GPIO_WritePin(GOAL_LED_GPIO_Port, GOAL_LED_Pin, GPIO_PIN_RESET);
      }
    }

    if (!running)
    {
      return;
    }

    ball_x += vel_x;
    ball_y += vel_y;

    if (ball_y <= 0)
    {
      ball_y = 0;
      vel_y = -vel_y;
    }
    else if (ball_y >= (SCREEN_HEIGHT - BALL_SIZE))
    {
      ball_y = SCREEN_HEIGHT - BALL_SIZE;
      vel_y = -vel_y;
    }

    if (ball_x <= (4 + PADDLE_WIDTH))
    {
      if ((ball_y + BALL_SIZE) >= p1_y && ball_y <= (p1_y + PADDLE_HEIGHT))
      {
        ball_x = 4 + PADDLE_WIDTH;
        vel_x = -vel_x;
      }
      else if (ball_x <= 0)
      {
        ball_x = 64;
        ball_y = 32;
        vel_x = -vel_x;
        led_timer = 50;
        HAL_GPIO_WritePin(GOAL_LED_GPIO_Port, GOAL_LED_Pin, GPIO_PIN_SET);
      }
    }
    else if (ball_x >= (SCREEN_WIDTH - 4 - PADDLE_WIDTH - BALL_SIZE))
    {
      if ((ball_y + BALL_SIZE) >= p2_y && ball_y <= (p2_y + PADDLE_HEIGHT))
      {
        ball_x = SCREEN_WIDTH - 4 - PADDLE_WIDTH - BALL_SIZE;
        vel_x = -vel_x;
      }
      else if (ball_x >= (SCREEN_WIDTH - BALL_SIZE))
      {
        ball_x = 64;
        ball_y = 32;
        vel_x = -vel_x;
        led_timer = 50;
        HAL_GPIO_WritePin(GOAL_LED_GPIO_Port, GOAL_LED_Pin, GPIO_PIN_SET);
      }
    }
  }
}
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
