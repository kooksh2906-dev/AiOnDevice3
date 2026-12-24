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
uint8_t echo_tx_byte; /* 송신이 끝날 때까지 보존할 별도 버퍼 */
volatile uint8_t echo_tx_busy = 0;
volatile uint32_t echo_tx_dropped = 0;
volatile uint32_t rx_rearm_errors = 0;
volatile uint32_t uart_errors = 0;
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
  /* 최초 1바이트 수신을 시작하고, 이후 완료 콜백에서 다시 등록합니다. */
  if(HAL_UART_Receive_IT(&huart2, (uint8_t *)aRxBuffer, 1) != HAL_OK){
    rx_rearm_errors++;
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    timertick_process();
    /* UART 송수신 완료는 콜백에서 처리합니다. */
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
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		if(echo_tx_busy == 0){
			/* TX 버퍼는 완료 콜백까지 다시 사용하지 않습니다. */
			echo_tx_byte = aRxBuffer[0];
			echo_tx_busy = 1;
			if(HAL_UART_Transmit_IT(huart, &echo_tx_byte, 1) != HAL_OK){
				echo_tx_busy = 0;
				echo_tx_dropped++;
			}
		}
		else{
			/* 큐가 없으므로 송신 중 도착한 바이트는 보류하지 않습니다. */
			echo_tx_dropped++;
		}
		if(HAL_UART_Receive_IT(huart, aRxBuffer, 1) != HAL_OK){
			rx_rearm_errors++;
		}
	}
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		echo_tx_busy = 0;
	}
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		/* 오류 횟수만 기록합니다. 오류별 복구·재시작은 별도 설계가 필요합니다. */
		uart_errors++;
	}
}
/* USER CODE END 4 */
