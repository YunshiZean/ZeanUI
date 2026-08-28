#ifndef __UART_CONFIG_H
#define __UART_CONFIG_H

#include "main.h"
#include <stdbool.h>

#define UART1_RX_BUFFER_SIZE 10U //接收缓冲区
#define UART1_TX_QUEUE_DEPTH 8U //发送队列深度
#define UART1_TX_ITEM_SIZE   64U //发送队列项目长度

HAL_StatusTypeDef UART1_Send(const uint8_t *data, uint16_t length);
void UART1_TxInit(void);

extern char uart1_rx_data[UART1_RX_BUFFER_SIZE];
extern bool uart1_rx_flag;





#endif
