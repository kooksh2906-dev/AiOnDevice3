#ifndef USART_H
#define USART_H
#include "main.h"

/* USER CODE BEGIN Includes */
#include <stdbool.h>
/* USER CODE END Includes */

extern UART_HandleTypeDef huart2;
void MX_USART2_UART_Init(void);

/* USER CODE BEGIN Private defines */
#define USART2_QUEUE_SIZE 5U
typedef enum{
	UART_ENQUEUE_OK = 0,
	UART_ENQUEUE_ERROR_BY_FULL = -1
} UART_ENQUEUE_STATUS;
typedef enum{
	UART_DEQUEUE_OK = 0,
	UART_DEQUEUE_ERROR_BY_FULL = -1,
	UART_DEQUEUE_ERROR_BY_NULL = -2
} UART_DEQUEUE_STATUS;
extern uint8_t usart2_rxdata;
extern volatile uint32_t usart2_queue_dropped;
extern volatile uint32_t usart2_rx_rearm_errors;
extern volatile uint32_t usart2_uart_errors;
/* USER CODE END Private defines */

/* USER CODE BEGIN Prototypes */
bool usart2_IsFullQueue(void);
bool usart2_IsEmptyQueue(void);
int8_t usart2_EnQueue(uint8_t data);
int8_t usart2_DeQueue(uint8_t *pdata);
/* USER CODE END Prototypes */
#endif
