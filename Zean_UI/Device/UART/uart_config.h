/**
 * @file       : uart_config.h
 * @brief      : UART 通信配置与驱动接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件声明 USART1 的 DMA 收发接口，并集中提供缓冲区尺寸配置宏。
 *
 *               【配置宏】
 *               UART1_RX_BUFFER_SIZE : 接收缓冲区大小，决定单帧最大接收长度。
 *               UART1_TX_QUEUE_DEPTH : 发送队列深度，决定可缓存的待发送帧数。
 *               UART1_TX_ITEM_SIZE   : 单帧最大发送长度，超出需调用方分片。
 *
 *               【接口说明】
 *               UART1_TxInit : 初始化发送队列，首次发送前需调用。
 *               UART1_Send   : 拷贝数据入队并异步发出，非阻塞。
 *
 *               接收缓冲与标志位为全局变量，收发机制见 uart_config.c 文件头。
 */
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
