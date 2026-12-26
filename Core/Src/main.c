/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "mpu6050.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
mpu_t mpu;
bool mpu_ok = false;
bool read_ok = false;
char uart_buf[128];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN 0 */
static void Led_Set(bool on)
{
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, on ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

static void Led_Blink(uint8_t count, uint32_t on_ms, uint32_t off_ms)
{
  for (uint8_t i = 0; i < count; i++)
  {
    Led_Set(true);
    HAL_Delay(on_ms);
    Led_Set(false);
    HAL_Delay(off_ms);
  }
}

static void Uart_SendLine(const char *msg)
{
  int n = snprintf(uart_buf, sizeof(uart_buf), "%s\r\n", msg);
  if (n > 0)
  {
    uint16_t len = (n < (int)sizeof(uart_buf)) ? (uint16_t)n : (uint16_t)(sizeof(uart_buf) - 1U);
    HAL_UART_Transmit(&huart1, (uint8_t *)uart_buf, len, 100);
  }
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();

  /* USER CODE BEGIN 2 */
  Led_Set(false);
  HAL_Delay(100);

  mpu_ok = MPU_Start(&mpu, &hi2c1);
  if (mpu_ok)
  {
    Uart_SendLine("STAT:MPU_OK");
    if (MPU_Calibrate_Gyro(&mpu))
    {
      Uart_SendLine("STAT:CALIBRATE_OK");

      int n = snprintf(uart_buf, sizeof(uart_buf),
                       "OFFSET_X:%d OFFSET_Y:%d OFFSET_Z:%d\r\n",
                       (int)(mpu.x_gyro_offset * 100.0f),
                       (int)(mpu.y_gyro_offset * 100.0f),
                       (int)(mpu.z_gyro_offset * 100.0f));
      if (n > 0)
      {
        uint16_t len = (n < (int)sizeof(uart_buf)) ? (uint16_t)n : (uint16_t)(sizeof(uart_buf) - 1U);
        HAL_UART_Transmit(&huart1, (uint8_t *)uart_buf, len, 100);
      }
      Led_Blink(3, 80, 80);
    }
    else
    {
      Uart_SendLine("STAT:CALIBRATE_FAIL");
    }
  }
  else
  {
    Uart_SendLine("STAT:MPU_FAIL");
    Led_Set(true);
    HAL_Delay(400);
    Led_Set(false);
  }

  uint32_t last_tick = HAL_GetTick();
  uint32_t tx_div = 0;
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN WHILE */
    uint32_t now = HAL_GetTick();

    if (mpu_ok)
    {
      if ((now - last_tick) >= 4U) /* 250 Hz (4 ms) */
      {
        last_tick = now;
        read_ok = MPU_ReadData(&mpu);

        if (read_ok)
        {
          float gx_cal = mpu.x_gyroscope_dps - mpu.x_gyro_offset;
          float gy_cal = mpu.y_gyroscope_dps - mpu.y_gyro_offset;
          float gz_cal = mpu.z_gyroscope_dps - mpu.z_gyro_offset;

          tx_div++;
          if ((tx_div % 12U) == 0U) /* ~20 Hz UART + LED */
          {
            int len = snprintf(uart_buf, sizeof(uart_buf),
                               "AX:%d AY:%d AZ:%d | GX100:%d GY100:%d GZ100:%d\r\n",
                               mpu.x_acceleration, mpu.y_acceleration, mpu.z_acceleration,
                               (int)(gx_cal * 100.0f),
                               (int)(gy_cal * 100.0f),
                               (int)(gz_cal * 100.0f));
            if (len > 0)
            {
              uint16_t tx_len = (len < (int)sizeof(uart_buf)) ? (uint16_t)len : (uint16_t)(sizeof(uart_buf) - 1U);
              HAL_UART_Transmit(&huart1, (uint8_t *)uart_buf, tx_len, 100);
            }
            HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
          }
        }
        else
        {
          Uart_SendLine("STAT:READ_FAIL");
        }
      }
    }
    else
    {
      if ((now - last_tick) >= 500U)
      {
        last_tick = now;
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
      }
    }
    /* USER CODE END WHILE */
  }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  (void)file;
  (void)line;
}
#endif
