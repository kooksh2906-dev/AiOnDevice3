/* TIM과 GPIO의 소스·헤더를 주변장치별로 생성한 구성을 기준으로 합니다. */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "tim.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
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
/* USER CODE BEGIN PV */
volatile uint32_t timertick = 0;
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

  /* USER CODE BEGIN 2 */
  /* LED를 일정 시간 High로 유지한 뒤 Low로 전환합니다. */
  LED_OnOff(LD2_Pin, 1000);
  /* 초기 LED 동작이 끝난 후 TIM2 Update Interrupt를 시작합니다. */
  HAL_TIM_Base_Start_IT(&htim2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    timertick_process();
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2)
  {
    timertick++; /* TIM2의 1ms 주기마다 증가합니다. */
  }
}

void timertick_process(void)
{
  static uint32_t last_tick = 0;

  /* 같은 틱을 여러 번 처리하지 않습니다. */
  if (timertick != last_tick)
  {
    last_tick = timertick;
    /* 정확한 배수 틱을 놓치면 해당 LED 전환도 놓칠 수 있습니다. */
    if ((timertick > 0) && (timertick % 1000 == 0))
    {
      HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
    }
  }
}
void LED_OnOff(uint16_t GPIO_Pin, int interval)
{
  /* 인자로 전달한 핀의 포트는 LD2_GPIO_Port로 고정되어 있습니다. */
  HAL_GPIO_WritePin(LD2_GPIO_Port, GPIO_Pin, GPIO_PIN_SET);
  HAL_Delay(interval); /* 지정 시간 동안 호출 흐름이 대기합니다. */
  HAL_GPIO_WritePin(LD2_GPIO_Port, GPIO_Pin, GPIO_PIN_RESET);
}
/* USER CODE END 4 */
