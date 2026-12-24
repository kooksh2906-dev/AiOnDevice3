#include "usart.h"

/* USER CODE BEGIN 0 */
/* ISR은 rear를, 메인 루프는 front를 갱신합니다. 한 칸은 빈 상태 구분용입니다. */
static volatile uint8_t uart2_buffer[UART2_QUEUE_SIZE];
static volatile uint8_t front = 0;
static volatile uint8_t rear = 0;
uint8_t uart2_rx_byte;
volatile uint32_t uart2_queue_dropped = 0;
volatile uint32_t uart2_rx_rearm_errors = 0;
volatile uint32_t uart2_errors = 0;
/* USER CODE END 0 */

/* USER CODE BEGIN 1 */
bool uart2_enqueue(uint8_t item){
	uint8_t next = (rear + 1U) % UART2_QUEUE_SIZE;
	if(next == front){
		uart2_queue_dropped++;
		return false;
	}
	uart2_buffer[next] = item; /* 데이터를 기록한 뒤 rear를 공개합니다. */
	rear = next;
	return true;
}

bool uart2_dequeue(uint8_t *item){
	if(item == NULL || front == rear){
		return false;
	}
	uint8_t next = (front + 1U) % UART2_QUEUE_SIZE;
	*item = uart2_buffer[next]; /* 읽기를 마친 뒤 해당 칸을 비웁니다. */
	front = next;
	return true;
}
/* USER CODE END 1 */
