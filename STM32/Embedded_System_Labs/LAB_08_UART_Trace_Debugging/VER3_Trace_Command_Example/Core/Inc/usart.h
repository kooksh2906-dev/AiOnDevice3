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
extern uint8_t usart2_rxdata;
extern volatile uint32_t usart2_queue_dropped;
extern volatile uint32_t usart2_rx_rearm_errors;
extern volatile uint32_t usart2_uart_errors;
/* USER CODE END Private defines */

/* USER CODE BEGIN Prototypes */
bool usart2_IsFullQueue(void);
bool usart2_IsEmptyQueue(void);
bool usart2_EnQueue(uint8_t data);
bool usart2_DeQueue(uint8_t *data);
/* USER CODE END Prototypes */
#endif
