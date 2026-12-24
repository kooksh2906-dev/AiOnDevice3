#include "usart.h"

/* USER CODE BEGIN Includes */
#include <stddef.h>
/* USER CODE END Includes */

/* USER CODE BEGIN 0 */
static volatile uint8_t usart2_queue[USART2_QUEUE_SIZE];
static volatile uint8_t usart2_front = 0;
static volatile uint8_t usart2_rear = 0;
uint8_t usart2_rxdata;
volatile uint32_t usart2_queue_dropped = 0;
volatile uint32_t usart2_rx_rearm_errors = 0;
volatile uint32_t usart2_uart_errors = 0;
/* USER CODE END 0 */

/* USER CODE BEGIN 1 */
bool usart2_IsFullQueue(void){
	return ((usart2_rear + 1U) % USART2_QUEUE_SIZE) == usart2_front;
}

bool usart2_IsEmptyQueue(void){
	return usart2_front == usart2_rear;
}

bool usart2_EnQueue(uint8_t data){
	uint8_t next = (usart2_rear + 1U) % USART2_QUEUE_SIZE;
	if(next == usart2_front){
		usart2_queue_dropped++;
		return false;
	}
	usart2_queue[next] = data; /* 데이터 기록 후 rear를 갱신합니다. */
	usart2_rear = next;
	return true;
}

bool usart2_DeQueue(uint8_t *data){
	if(data == NULL || usart2_IsEmptyQueue()){
		return false;
	}
	uint8_t next = (usart2_front + 1U) % USART2_QUEUE_SIZE;
	*data = usart2_queue[next]; /* 읽은 뒤에 해당 칸을 비웁니다. */
	usart2_front = next;
	return true;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		usart2_EnQueue(usart2_rxdata);
		/* 큐가 가득 차도 다음 수신을 등록합니다. */
		if(HAL_UART_Receive_IT(huart, &usart2_rxdata, 1) != HAL_OK){
			usart2_rx_rearm_errors++;
		}
	}
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		/* 오류 기록만 수행하며 오류별 복구는 구현하지 않습니다. */
		usart2_uart_errors++;
	}
}
/* USER CODE END 1 */
