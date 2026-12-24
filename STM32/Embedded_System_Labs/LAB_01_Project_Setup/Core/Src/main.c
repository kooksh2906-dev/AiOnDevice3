/* LAB 01: CubeIDE main.c 사용자 코드 배치 복원 템플릿.
 * 원본 CubeMX 생성 코드와 설정이 없어 독립 실행 및 빌드할 수 없습니다.
 * 별도 tim.c/usart.c로 생성한 경우를 가정한 구조입니다.
 */
#error "LAB 01의 원본 CubeMX 초기화 코드와 설정을 확인하여 프로젝트에 적용하세요."

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "tim.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>   /* sprintf */
#include <string.h>  /* strlen */
/* USER CODE END Includes */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
char aTxBuffer[1024]; /* 서식이 적용된 UART 송신 문자열 */
int nbtime = 1;       /* 원문과 동일: 첫 전위 증가 후 2 출력 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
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

  /* 아래 초기화 함수 및 SystemClock_Config 정의는 CubeMX 생성 코드가 필요합니다. */
  MX_GPIO_Init();
  MX_TIM2_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  /* TIM2의 update interrupt를 시작합니다. 실제 주기는 CubeMX 설정에 따릅니다. */
  HAL_TIM_Base_Start_IT(&htim2);
  /* USER CODE END 2 */

  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* 실습 원문은 타이머 인스턴스 구분 없이 콜백에서 UART를 송신합니다.
   * htim은 원문의 동작을 유지하기 위해 추가 필터 없이 둡니다.
   * 폴링 송신과 서식 처리는 ISR 체류 시간을 늘릴 수 있습니다. */
  sprintf(aTxBuffer, "STM32CubeMX rocks %d times \t", ++nbtime);
  HAL_UART_Transmit(&huart2, (uint8_t *)aTxBuffer, strlen(aTxBuffer), 5000);
}
/* USER CODE END 4 */
