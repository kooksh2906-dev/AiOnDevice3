#ifndef USART_H
#define USART_H
#include "main.h"

/* USER CODE BEGIN Includes */
#include <stdbool.h>
/* USER CODE END Includes */

extern UART_HandleTypeDef huart2;
void MX_USART2_UART_Init(void);

/* USER CODE BEGIN Private defines */
extern uint8_t usart2_rxdata;
/* USER CODE END Private defines */

/* USER CODE BEGIN Prototypes */
bool usart2_IsFullQueue(void);
void usart2_EnQueue(uint8_t data);
bool usart2_IsEmptyQueue(void);
uint8_t usart2_DeQueue(void);
/* USER CODE END Prototypes */
#endif
