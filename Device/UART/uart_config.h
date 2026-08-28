#ifndef __UART_CONFIG_H
#define __UART_CONFIG_H

#include "main.h"
#include <stdbool.h>

#define UART1_RX_BUFFER_SIZE 10U    /**< 接收缓冲区大小 (字节)，单帧最大接收长度 */
#define UART1_TX_QUEUE_DEPTH 8U     /**< 发送队列深度，可缓存的待发送帧数 */
#define UART1_TX_ITEM_SIZE   64U    /**< 单帧最大发送长度 (字节)，超出需调用方分片 */

/* 发送队列静态占用 UART1_TX_QUEUE_DEPTH * (UART1_TX_ITEM_SIZE + 2) 字节 RAM，调整宏时需留意内存开销 */

HAL_StatusTypeDef UART1_Send(const uint8_t *data, uint16_t length);
void UART1_TxInit(void);

extern char uart1_rx_data[UART1_RX_BUFFER_SIZE];    /**< 接收缓冲区，由 DMA 填充 */
extern bool uart1_rx_flag;                          /**< 接收完成标志，处理后需手动清零 */





#endif
