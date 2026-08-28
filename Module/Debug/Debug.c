/**
 * @file       : Debug.c
 * @brief      : 调试模块 (基于UART1)
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件提供基于 UART1 的调试功能。
 *               实现了通过 DMA 空闲中断接收不定长数据，以及通过 DMA 发送格式化日志的功能。
 */
#include "Debug.h"
#include "Public.h"
#include "uart_config.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "usart.h"

/* 调试打印缓冲区大小 */
#define DEBUG_PRINTF_BUFFER_SIZE 50
/* UART1 发送数据缓冲区 */
static char uart1_tx_data[DEBUG_PRINTF_BUFFER_SIZE] = {0};

/**
 * @brief 调试模块初始化函数
 * @details 配置 UART1 使用 DMA 空闲中断接收不定长数据，并关闭 DMA 传输过半中断。
 *          只保留接收完成中断以提高效率，同时初始化发送标志位。
 */
void Debug_Init(void) {
    uart1_tx_flag = true;
    // 使用 Ex 函数启动 DMA 空闲中断接收，支持不定长数据
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t *)uart1_rx_data, sizeof(uart1_rx_data));
    // 关闭 DMA 传输过半中断 (HAL 库默认开启，此处仅关注接收完成或空闲中断)
    __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT);
}

/**
 * @brief 通过 UART1 发送格式化字符串 (printf 风格)
 * @param format 格式化字符串，支持标准 printf 格式说明符
 * @param ...    可变参数列表，与 format 中的格式说明符对应
 * @details 仅在 DEBUG 宏定义为 1 时生效。
 *          使用 vsnprintf 将格式化内容写入静态缓冲区，然后通过 DMA 异步发送。
 *          发送前会阻塞等待上一次发送完成，缓冲区大小限制为 DEBUG_PRINTF_BUFFER_SIZE 字节。
 */
void Debug_Printf(const char *format, ...) {
    // 只有当 DEBUG 宏定义为 1 时才执行
#if defined(DEBUG) && DEBUG == 1
    // 如果串口正在发送数据，则等待发送完成，避免数据冲突
    while (!uart1_tx_flag) {
    }

    va_list args;
    // 初始化可变参数列表
    va_start(args, format);
    // 将格式化字符串写入缓冲区，防止溢出
    int len = vsnprintf(uart1_tx_data, DEBUG_PRINTF_BUFFER_SIZE, format, args);
    // 结束可变参数列表的处理
    va_end(args);

    // 如果长度有效且未超出缓冲区大小，则通过 DMA 发送数据
    if (len > 0 && len < DEBUG_PRINTF_BUFFER_SIZE) {
        HAL_UART_Transmit_DMA(&huart1, (uint8_t *)uart1_tx_data, len);
        uart1_tx_flag = false; // 标记正在发送，等待 DMA 发送完成回调中重置为 true
    }
#endif
}

/**
 * @brief 检查是否有新的 UART 接收数据
 * @return true  - 有新的接收数据可用
 * @return false - 没有新数据
 * @details 检查全局标志位 uart1_rx_flag。
 *          注意：此函数仅检查状态，不会清除标志位。
 */
bool Debug_Input_Check(void) {
    return uart1_rx_flag;
}

/**
 * @brief 获取 UART 接收到的消息数据
 * @param buffer 用于存储接收数据的用户缓冲区指针
 * @param len    用户缓冲区大小 (字节)
 * @return true  - 成功获取消息并复制到 buffer
 * @return false - 没有新数据或用户缓冲区太小
 * @details 首先检查是否有新数据 (uart1_rx_flag)。
 *          然后验证用户缓冲区是否足够大以容纳接收到的字符串及末尾的 '\0'。
 *          如果条件满足，将数据拷贝到用户 buffer 并清除接收标志位。
 * @note   每次成功调用后，内部接收标志位 uart1_rx_flag 会被重置为 false。
 *         建议在使用前确保 buffer 已正确分配内存。
 */
bool Debug_Get_Message(char *buffer, uint16_t len) {
    // 检查是否有新数据到达
    if (!Debug_Input_Check()) {
        return false;
    }

    // 计算接收数据的长度
    uint16_t rx_len = (uint16_t)strlen((char *)uart1_rx_data);

    // 检查用户缓冲区是否足够大 (需要容纳字符串内容 + 末尾的 '\0')
    if (len <= rx_len) {
        return false;
    }

    // 拷贝数据到用户 buffer
    strcpy(buffer, (char *)uart1_rx_data);

    // 清除接收标志位，表示数据已被处理
    uart1_rx_flag = false;

    return true;
}
