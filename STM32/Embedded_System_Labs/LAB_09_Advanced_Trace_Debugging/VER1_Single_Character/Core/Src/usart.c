#include "usart.h"

/* USER CODE BEGIN Includes */
#include <stddef.h>
#include <stdio.h>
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
int8_t usart2_EnQueue(uint8_t data){
	uint8_t next = (usart2_rear + 1U) % USART2_QUEUE_SIZE;
	if(next == usart2_front){
		usart2_queue_dropped++;
		printf(" USART2 queue full : file %s on line %d\r\n", __FILE__, __LINE__);
		return UART_ENQUEUE_ERROR_BY_FULL;
	}
	usart2_queue[next] = data;
	usart2_rear = next;
	return UART_ENQUEUE_OK;
}
int8_t usart2_DeQueue(uint8_t *pdata){
	if(pdata == NULL){
		return UART_DEQUEUE_ERROR_BY_NULL;
	}
	if(usart2_IsEmptyQueue()){
		return UART_DEQUEUE_ERROR_BY_FULL;
	}
	usart2_front = (usart2_front + 1U) % USART2_QUEUE_SIZE;
	pdata = (uint8_t *)&usart2_queue[usart2_front]; /* 포인터 지역 복사본만 변경 */
	(void)pdata;
	return UART_DEQUEUE_OK;
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		usart2_EnQueue(usart2_rxdata);
		if(HAL_UART_Receive_IT(huart, &usart2_rxdata, 1) != HAL_OK){
			usart2_rx_rearm_errors++;
		}
	}
}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		usart2_uart_errors++; /* 복구 및 재등록은 별도 설계가 필요합니다. */
	}
}
/* USER CODE END 1 */
