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
#define aRxBufferSIze 0xFF
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
volatile uint32_t timertick = 0;
uint8_t aTxBuffer[] = "\n\rUART Example 3 (Transmission Success !!)\n\r\n\r";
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
    /* 1바이트 수신에 성공한 경우 같은 바이트를 다시 전송합니다. */
    if(HAL_UART_Receive(&huart2, (uint8_t *)aRxBuffer, 1, 10) == HAL_OK){
      HAL_UART_Transmit(&huart2, (uint8_t *)aRxBuffer, 1, 10);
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
	static uint32_t last_tick = 0;
	uint32_t current_tick = timertick; /* 공유 틱은 읽기만 합니다. */

	/* 정확한 배수 틱을 놓쳐도 경과 시간이 1000ms 이상이면 처리합니다. */
	if((uint32_t)(current_tick - last_tick) >= 1000U){
		last_tick = current_tick; /* 지연된 여러 주기는 한 번만 처리합니다. */
		HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
	}
}
void LED_OnOff(uint16_t GPIO_Pin, int interval){
	if(GPIO_Pin == LD2_Pin){
		HAL_GPIO_WritePin(LD2_GPIO_Port, GPIO_Pin, GPIO_PIN_SET);
		HAL_Delay(interval); /* 지정 시간 동안 호출 흐름이 대기합니다. */
		HAL_GPIO_WritePin(LD2_GPIO_Port, GPIO_Pin, GPIO_PIN_RESET);
	}
}
/* USER CODE END 4 */
