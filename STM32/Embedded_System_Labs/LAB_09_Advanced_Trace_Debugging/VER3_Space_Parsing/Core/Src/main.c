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
#include <string.h>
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
static bool is_tron = false;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void tracecmd_process(void);
void Error_Handler1(char *str, int line);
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
  /* 라이브러리 버퍼 설정에 따라 개행과 fflush의 동작을 확인합니다. */
  printf("\nVERSION: %s", APP_VERSION);
  printf("\nBuild Date: %s %s\n", __DATE__, __TIME__);
  printf("\n> "); fflush(stdout);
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
    tracecmd_process();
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

void trchar_chk(uint8_t ch, uint8_t *cmd, uint8_t *len, bool *complete){
	if(ch == '\r'){
		if(*len > 0){ cmd[*len] = '\0'; *complete = true; *len = 0; }
		else{ printf("\n> "); fflush(stdout); }
	}
	else if(ch == '\b'){
		if(*len > 0){ printf("\b \b"); fflush(stdout); (*len)--; }
	}
	else{
		/* 학습 기록의 길이 검사 없는 배열 저장을 보존합니다. */
		cmd[*len] = ch;
		(*len)++;
		printf("%c", ch); fflush(stdout);
	}
}

void trcmd_chk(uint8_t *cmd, bool *complete){
	static uint8_t words[2][MAX_CMD2_SIZE];
	memset(words, 0, sizeof(words));
	uint8_t *token;
	uint8_t *rest = cmd;
	uint8_t index = 0;
	if(*complete){
		while((token = (uint8_t *)strchr((char *)rest, ' ')) != NULL){
			*token = '\0';
			if(*rest != '\0' && index < 2){
				strcpy((char *)words[index], (char *)rest); /* 길이 검사 없음 */
				index++;
			}
			rest = token + 1;
		}
		if(*rest != '\0' && index < 2){
			strcpy((char *)words[index], (char *)rest);
		}
		if(words[0][0] != '\0'){
			if(strcmp((char *)words[0], "help") == 0){
				printf("\nhelp, version, queue status, timer status, uart status, tron, troff\n");
			}
			else if(strcmp((char *)words[0], "version") == 0){ printf("\n%s\n", APP_VERSION); }
			else if(strcmp((char *)words[0], "queue") == 0 && strcmp((char *)words[1], "status") == 0){
				if(usart2_IsFullQueue()){ printf("\nfull\n"); }
				if(usart2_IsEmptyQueue()){ printf("\nempty\n"); }
			}
			else if(strcmp((char *)words[0], "timer") == 0 && strcmp((char *)words[1], "status") == 0){ printf("\nplease add user code about timer pherpieharal\n"); }
			else if(strcmp((char *)words[0], "uart") == 0 && strcmp((char *)words[1], "status") == 0){ printf("\nplease add user code about uart pherpieharal\n"); }
			else if(strcmp((char *)words[0], "tron") == 0){ printf("\nTrace On!\n"); is_tron = true; }
			else if(strcmp((char *)words[0], "troff") == 0){ printf("\nTrace Off!\n"); is_tron = false; }
			else{ printf("\ninvalid trace command\n"); }
			*complete = false;
			printf("\n> "); fflush(stdout);
		}
	}
}

void tracecmd_process(void){
	uint8_t data = 0;
	static uint8_t cmd[MAX_CMD_SIZE] = {0};
	static uint8_t len = 0;
	static bool complete = false;
	if(usart2_DeQueue(&data) == UART_DEQUEUE_OK){
		trchar_chk(data, cmd, &len, &complete);
		trcmd_chk(cmd, &complete);
	}
	else if(is_tron){
		printf(" USART2 queue empty : file %s on line %d\n", __FILE__, __LINE__);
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
void Error_Handler1(char *str, int line){
	printf("Booting Error: %s on line %d \r\n", str, line);
}
/* USER CODE END 4 */
