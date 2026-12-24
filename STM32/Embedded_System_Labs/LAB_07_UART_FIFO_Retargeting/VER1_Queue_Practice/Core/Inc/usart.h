#ifndef USART_H
#define USART_H

#include "main.h"

/* USER CODE BEGIN Includes */
#include <stdbool.h>
/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */
#define MAX_QUEUE_SIZE 5
#define aRxBufferSIze 0xFF
typedef uint8_t element;
extern uint8_t uart2_buffer[MAX_QUEUE_SIZE];
extern uint8_t front;
extern uint8_t rear;
extern uint8_t aRxBuffer[aRxBufferSIze];
/* USER CODE END Private defines */

extern UART_HandleTypeDef huart2;
void MX_USART2_UART_Init(void);

/* USER CODE BEGIN Prototypes */
uint8_t uart2_empty(void);
uint8_t uart2_full(void);
void uart2_enqueue(element item);
element uart2_dequeue(void);
/* USER CODE END Prototypes */
#endif
