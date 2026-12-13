/* hello_world - printf over USART1 + 1-byte interrupt echo + LED heartbeat.
   Ported from STM32H750VBT6_PRO\\SDK\\hello_world to G491_NANO. */
#include "main.h"
#include "usart.h"
#include "gpio.h"

#include <stdio.h>

#define HELLO_BLINK_PERIOD_MS   500U
#define HELLO_LED_PORT          GPIOC
#define HELLO_LED_PIN           (GPIO_PIN_1)
#define HELLO_LED_CLK_ENABLE()  __HAL_RCC_GPIOC_CLK_ENABLE()

static uint8_t rx1_buf;

void SystemClock_Config(void);

int fputc(int ch, FILE *f)
{
  (void)f;
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFFU);
  return ch;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART1)
  {
    HAL_UART_Transmit(&huart1, &rx1_buf, 1, 1000U);
    HAL_UART_Receive_IT(&huart1, &rx1_buf, 1);
  }
}

static void Hello_LedInit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  HELLO_LED_CLK_ENABLE();
  GPIO_InitStruct.Pin = HELLO_LED_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(HELLO_LED_PORT, &GPIO_InitStruct);
}

static void PrintBanner(void)
{
  printf("\r\n=====================================\r\n");
  printf(" G491_NANO\r\n");
  printf(" MCU    : STM32G491VET6\r\n");
  printf(" USART1 : PA9(TX) / PA10(RX) 115200 8N1\r\n");
  printf(" UID    : %08lX-%08lX-%08lX\r\n",
         (unsigned long)HAL_GetUIDw0(),
         (unsigned long)HAL_GetUIDw1(),
         (unsigned long)HAL_GetUIDw2());
  printf(" Type any character, it is echoed back.\r\n");
  printf("=====================================\r\n");
}

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  Hello_LedInit();

  PrintBanner();
  HAL_UART_Receive_IT(&huart1, &rx1_buf, 1);

  while (1)
  {
    HAL_GPIO_TogglePin(HELLO_LED_PORT, HELLO_LED_PIN);
    HAL_Delay(HELLO_BLINK_PERIOD_MS);
  }
}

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV6;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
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

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

#ifdef  USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  (void)file;
  (void)line;
}
#endif
