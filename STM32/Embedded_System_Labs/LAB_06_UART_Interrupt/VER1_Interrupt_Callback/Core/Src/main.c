/* TIM과 GPIO의 소스·헤더를 주변장치별로 생성한 구성을 기준으로 합니다. */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "tim.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define countof(a) (sizeof(a) / sizeof(*(a)))
#define aTxBufferSIze (countof(aTxBuffer) - 1)
#define aTxBufferSIze_3 (countof(aTxBuffer_3) - 1)
#define aRxBufferSIze 0xFF
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
volatile uint32_t timertick = 0;
uint8_t aTxBuffer[] = "\n\rUART Example 3 (Transmission Success !!)\n\r\n\r";
uint8_t aTxBuffer_3[] = "\n\n\rA Message from HAL_UART_TxCpltCallback() !!\n\r\n\r";
uint8_t aRxBuffer[aRxBufferSIze];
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
  /* USART2 설정을 초기화하고 시작 메시지를 폴링으로 전송합니다. */
  HAL_UART_Init(&huart2);
  HAL_UART_Transmit(&huart2, (uint8_t *)aTxBuffer, aTxBufferSIze, 0xFFFF);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    timertick_process();
    /* 원문과 같이 메인 루프에서 1바이트 인터럽트 수신을 요청합니다. */
    HAL_UART_Receive_IT(&huart2, (uint8_t *)aRxBuffer, 1);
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
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		/* 원문은 인터럽트 송신 완료 콜백에서 폴링 송신을 수행합니다. */
		HAL_UART_Transmit(&huart2, (uint8_t *)aTxBuffer_3, aTxBufferSIze_3, 0xFFFF);
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		/* 수신한 1바이트를 인터럽트 방식으로 송신합니다. */
		HAL_UART_Transmit_IT(&huart2, (uint8_t *)aRxBuffer, 1);
	}
}
/* USER CODE END 4 */
