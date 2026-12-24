/* TIM과 GPIO의 소스·헤더를 주변장치별로 생성한 구성을 기준으로 합니다. */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "tim.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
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
#define countof(a) (sizeof(a) / sizeof(*(a)))
#define aTxBufferSIze (countof(aTxBuffer) - 1)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
volatile uint32_t timertick = 0;
uint8_t aTxBuffer[] = "UART Example 3 (Transmission Success !!)";

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void timertick_process(void);
void LED_OnOff(uint16_t GPIO_Pin, int interval);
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
  /* 시스템 클럭과 GPIO·TIM2 초기화는 CubeMX 생성 코드에 따릅니다. */
  MX_GPIO_Init();
  MX_TIM2_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  /* LED를 일정 시간 High로 유지한 뒤 Low로 전환합니다. */
  LED_OnOff(LD2_Pin, 1000);
  /* 초기 LED 동작이 끝난 후 TIM2 Update Interrupt를 시작합니다. */
  HAL_TIM_Base_Start_IT(&htim2);
  /* printf 출력 경로를 USART2로 연결하여 시작 메시지를 출력합니다. */
  printf("\r\n%s\r\n", aTxBuffer);
  /* 최초 1바이트 수신을 등록합니다. */
  if(HAL_UART_Receive_IT(&huart2, &uart2_rx_byte, 1) != HAL_OK){
    uart2_rx_rearm_errors++;
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    timertick_process();
    /* IRQ가 큐에 저장한 데이터를 메인 루프에서 꺼내 출력합니다. */
    uint8_t rx_data;
    if(uart2_dequeue(&rx_data)){
      printf("%c\r\n", rx_data);
    }
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
  if (htim->Instance == TIM2){
    timertick++; /* TIM2의 1ms 주기마다 증가합니다. */
  }
}

void timertick_process(void){
	static uint32_t last__tick = 0;

	if(timertick != last__tick){
		last__tick = timertick;
		if((timertick > 0) && (timertick % 1000 == 0)){
			HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
		}
	}
}
void LED_OnOff(uint16_t GPIO_Pin, int interval){
	if(GPIO_Pin == LD2_Pin){
		HAL_GPIO_WritePin(LD2_GPIO_Port, GPIO_Pin, GPIO_PIN_SET);
		HAL_Delay(interval); /* 지정 시간 동안 호출 흐름이 대기합니다. */
		HAL_GPIO_WritePin(LD2_GPIO_Port, GPIO_Pin, GPIO_PIN_RESET);
	}
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		/* 큐가 가득 차면 enqueue가 드롭 횟수를 기록합니다. */
		uart2_enqueue(uart2_rx_byte);
		if(HAL_UART_Receive_IT(huart, &uart2_rx_byte, 1) != HAL_OK){
			uart2_rx_rearm_errors++;
		}
	}
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		/* 오류를 기록하며, 오류 종류별 복구는 별도 설계가 필요합니다. */
		uart2_errors++;
	}
}

PUTCHAR_PROTOTYPE{
	uint8_t tx_byte = (uint8_t)ch;
	/* 폴링 송신이므로 printf는 호출한 문맥을 대기시킵니다. */
	if(HAL_UART_Transmit(&huart2, &tx_byte, 1, 0xFFFF) != HAL_OK){
		return -1;
	}
	return ch;
}
/* USER CODE END 4 */
