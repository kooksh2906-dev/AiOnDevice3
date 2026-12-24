#include "usart.h"

/* USER CODE BEGIN 0 */
uint8_t uart2_buffer[MAX_QUEUE_SIZE];
uint8_t front = 0;
uint8_t rear = 0;
uint8_t aRxBuffer[aRxBufferSIze];
/* USER CODE END 0 */

/* USER CODE BEGIN 1 */
uint8_t uart2_empty(void){
	return true;
}

uint8_t uart2_full(void){
	return true;
}

void uart2_enqueue(element item){
	rear = (rear + 1) % MAX_QUEUE_SIZE;
	if(front == rear){
		uart2_full();
	}
	uart2_buffer[rear] = item;
}

element uart2_dequeue(void){
	if(front == rear){
		return uart2_empty();
	}
	front = (front + 1) % MAX_QUEUE_SIZE;
	return uart2_buffer[front];
}
/* USER CODE END 1 */
