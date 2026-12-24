/* GPIO·TIM·USART를 주변장치별 파일로 생성한 구성을 기준으로 합니다. */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "tim.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
volatile uint32_t timertick = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void trace_process(void);
void timertick_process(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */

int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_TIM2_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim2);
  setvbuf(stdout, NULL, _IONBF, 0);
  printf("\r\nVERSION: %s", APP_VERSION);
  printf("\r\nBuild Date: %s %s\r\n", __DATE__, __TIME__);
  printf("\r\n > ");
  /* 최초 수신 시작은 생성 프로젝트의 초기화 후 실행합니다. */
  if(HAL_UART_Receive_IT(&huart2, &usart2_rxdata, 1) != HAL_OK){
    usart2_rx_rearm_errors++;
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    trace_process();
    timertick_process();
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim->Instance == TIM2){
		timertick++;
	}
}

void trace_process(void){
	uint8_t data;
	static uint8_t cmd;
	static bool has_cmd = false;

	if(!usart2_DeQueue(&data)){
		return;
	}
	if(data == '\r'){
		if(has_cmd){
			switch(cmd){
			case '?':
				printf("\r\n? : help, q : queue, t : timer, u : UART\r\n");
				break;
			case 'q':
				printf("\r\nqueue empty: %u, full: %u\r\n",
					(unsigned)usart2_IsEmptyQueue(), (unsigned)usart2_IsFullQueue());
				break;
			case 't':
				printf("\r\nTIM2 ticks: %lu\r\n", (unsigned long)timertick);
				break;
			case 'u':
				printf("\r\ndropped: %lu, rearm errors: %lu, UART errors: %lu\r\n",
					(unsigned long)usart2_queue_dropped,
					(unsigned long)usart2_rx_rearm_errors,
					(unsigned long)usart2_uart_errors);
				break;
			default:
				printf("\r\ninvalid trace command\r\n");
				break;
			}
			has_cmd = false;
		}
		printf("\r\n > ");
	}
	else if(data == '\b' || data == 0x7FU){
		if(has_cmd){
			has_cmd = false;
			printf("\b \b");
		}
	}
	else if(data >= 0x20U && data <= 0x7EU && !has_cmd){
		cmd = data; /* 한 글자 명령만 받습니다. */
		has_cmd = true;
		printf("%c", data);
	}
}

void timertick_process(void){
	static uint32_t last_tick = 0;
	uint32_t current_tick = timertick;
	if((uint32_t)(current_tick - last_tick) >= 1000U){
		last_tick = current_tick;
		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
	}
}
 
PUTCHAR_PROTOTYPE{
	uint8_t tx_byte = (uint8_t)ch;
	if(HAL_UART_Transmit(&huart2, &tx_byte, 1, 0xFFFF) != HAL_OK){
		return -1;
	}
	return ch;
}
/* USER CODE END 4 */
