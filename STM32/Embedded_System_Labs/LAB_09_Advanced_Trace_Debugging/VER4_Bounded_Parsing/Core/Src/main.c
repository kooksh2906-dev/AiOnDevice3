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

static bool parse_words(const char *line, char words[2][MAX_CMD2_SIZE]){
	unsigned count = 0;
	while(*line != '\0'){
		while(*line == ' '){ line++; }
		if(*line == '\0'){ break; }
		if(count >= 2U){ return false; }
		unsigned n = 0;
		while(*line != '\0' && *line != ' '){
			if(n >= MAX_CMD2_SIZE - 1U){ return false; }
			words[count][n++] = *line++;
		}
		words[count][n] = '\0';
		count++;
	}
	return count > 0U;
}

static void trcmd_chk(const char *cmd){
	char words[2][MAX_CMD2_SIZE] = {{0}};
	if(!parse_words(cmd, words)){
		printf("\ninvalid or too-long command\n");
	}
	else if(strcmp(words[0], "help") == 0 && words[1][0] == '\0'){
		printf("\nhelp, version, queue status, timer status, uart status, tron, troff\n");
	}
	else if(strcmp(words[0], "version") == 0 && words[1][0] == '\0'){ printf("\n%s\n", APP_VERSION); }
	else if(strcmp(words[0], "queue") == 0 && strcmp(words[1], "status") == 0){
		printf("\nqueue empty: %u, full: %u\n", (unsigned)usart2_IsEmptyQueue(), (unsigned)usart2_IsFullQueue());
	}
	else if(strcmp(words[0], "timer") == 0 && strcmp(words[1], "status") == 0){ printf("\nplease add user code about timer peripheral\n"); }
	else if(strcmp(words[0], "uart") == 0 && strcmp(words[1], "status") == 0){ printf("\nplease add user code about uart peripheral\n"); }
	else if(strcmp(words[0], "tron") == 0 && words[1][0] == '\0'){ is_tron = true; printf("\nTrace On!\n"); }
	else if(strcmp(words[0], "troff") == 0 && words[1][0] == '\0'){ is_tron = false; printf("\nTrace Off!\n"); }
	else{ printf("\ninvalid trace command\n"); }
}

void tracecmd_process(void){
	static char cmd[MAX_CMD_SIZE];
	static uint8_t len = 0;
	static bool overflow = false;
	static uint32_t last_reported = 0;
	uint8_t data;
	uint32_t dropped = usart2_queue_dropped;
	if(is_tron && dropped != last_reported){
		printf("\nqueue dropped: %lu\n", (unsigned long)dropped); fflush(stdout);
		last_reported = dropped;
	}
	if(usart2_DeQueue(&data) != UART_DEQUEUE_OK){ return; }
	if(data == '\r'){
		if(overflow){ printf("\ninput too long\n"); }
		else if(len > 0){ cmd[len] = '\0'; trcmd_chk(cmd); }
		len = 0;
		overflow = false;
		printf("\n> "); fflush(stdout);
	}
	else if(overflow){
		/* 너무 긴 줄은 CR까지 무시하고 실행하지 않습니다. */
	}
	else if(data == '\b' || data == 0x7FU){
		if(len > 0){ len--; printf("\b \b"); fflush(stdout); }
	}
	else if(data >= 0x20U && data <= 0x7EU){
		if(len < MAX_CMD_SIZE - 1U){ cmd[len++] = (char)data; printf("%c", data); fflush(stdout); }
		else{ overflow = true; }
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
