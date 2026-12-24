#ifndef USART_H
#define USART_H

#include "main.h"

/* USER CODE BEGIN Includes */
#include <stdbool.h>
/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */
#define UART2_QUEUE_SIZE 5U
extern uint8_t uart2_rx_byte;
extern volatile uint32_t uart2_queue_dropped;
extern volatile uint32_t uart2_rx_rearm_errors;
extern volatile uint32_t uart2_errors;
/* USER CODE END Private defines */

extern UART_HandleTypeDef huart2;
void MX_USART2_UART_Init(void);

/* USER CODE BEGIN Prototypes */
bool uart2_enqueue(uint8_t item);
bool uart2_dequeue(uint8_t *item);
/* USER CODE END Prototypes */
#endif
