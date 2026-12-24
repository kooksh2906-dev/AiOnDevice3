#include "usart.h"

/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN 0 */
#define USART2_QUEUE_SIZE 5
uint8_t usart2_front = 0;
uint8_t usart2_rear = 0;
uint8_t usart2_queue[USART2_QUEUE_SIZE] = {0};
uint8_t usart2_rxdata = 0;
/* USER CODE END 0 */

/* USER CODE BEGIN 1 */
bool usart2_IsFullQueue(void){
	return ((usart2_rear + 1) % USART2_QUEUE_SIZE) == usart2_front;
}

void usart2_EnQueue(uint8_t data){
	usart2_rear = (usart2_rear + 1) % USART2_QUEUE_SIZE;
	usart2_queue[usart2_rear] = data;
}

bool usart2_IsEmptyQueue(void){
	return usart2_front == usart2_rear;
}

uint8_t usart2_DeQueue(void){
	usart2_front = (usart2_front + 1) % USART2_QUEUE_SIZE;
	return usart2_queue[usart2_front];
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	if(huart->Instance == USART2){
		if(usart2_IsFullQueue() == true){
			printf("Queue Full Error: %s on line %d \r\n", __FILE__, __LINE__);
			return; /* 이 경로에서는 수신이 재등록되지 않습니다. */
		}
		usart2_EnQueue(usart2_rxdata);
		if(HAL_UART_Receive_IT(huart, &usart2_rxdata, 1) != HAL_OK){
			/* 수신 재등록 오류 처리 필요 */
		}
	}
}
/* USER CODE END 1 */
