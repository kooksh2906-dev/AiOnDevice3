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
volatile bool one_second_tick = false;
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
    /* 최초 수신 등록 오류 처리 필요 */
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
		if((timertick % 1000) == 0){
			one_second_tick = true;
		}
	}
}

void trace_process(void){
	uint8_t data = 0;
	if(usart2_IsEmptyQueue() != true){
		data = usart2_DeQueue();
		if(data == '\r'){
			printf("\r\n > ");
		}
		else{
			printf("%c", data);
		}
	}
}

void timertick_process(void){
	if(one_second_tick){
		one_second_tick = false;
		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
	}
}
 
PUTCHAR_PROTOTYPE{
	HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, 0xFFFF);
	return ch;
}
/* USER CODE END 4 */
