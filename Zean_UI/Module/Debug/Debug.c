/**
 * @file       : Debug.c
 * @brief      : 调试模块 (基于 UART1)
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件在 UART1 驱动之上提供面向使用者的调试收发接口。
 *
 *               【发送】
 *               Debug_Printf 为 printf 风格接口，格式化后交给 UART1 发送队列异步发出。
 *               单条日志上限为 UART1_TX_ITEM_SIZE 字节，超长会被判为 HAL_ERROR 丢弃。
 *               仅当 DEBUG 宏定义为 1 时才真正格式化与发送，否则整体空实现、不占运行开销。
 *
 *               【接收】
 *               Debug_Input_Check 查询是否有新帧，Debug_Get_Message 取回数据并清除标志。
 *               底层为 DMA 空闲中断接收不定长数据，接收缓冲区为单缓冲，
 *               主程序需在下一帧到来前取走数据，否则会被覆盖。
 *
 *               【依赖】
 *               需先调用 Debug_Init 初始化发送队列并启动 DMA 接收。
 *
*                【注意！！！】
 *               该文件已经针对该项目进行了“特殊优化”，移植使用前请务必核对功能是否可用！
 */
#include "Debug.h"
#include "uart_config.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "usart.h"


/* 调试打印缓冲区大小 */
#define DEBUG_PRINTF_BUFFER_SIZE UART1_TX_ITEM_SIZE

/**
 * @brief 调试模块初始化函数
 * @details 配置 UART1 使用 DMA 空闲中断接收不定长数据，并关闭 DMA 传输过半中断。
 *          只保留接收完成中断以提高效率，同时初始化发送队列。
 */
void Debug_Init(void) {
#if defined(DEBUG) && DEBUG == 1
    UART1_TxInit();
    // 使用 Ex 函数启动 DMA 空闲中断接收，支持不定长数据
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t *)uart1_rx_data, sizeof(uart1_rx_data));
    // 关闭 DMA 传输过半中断 (HAL 库默认开启，此处仅关注接收完成或空闲中断)
    __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT);
#endif
}

/**
 * @brief 通过 UART1 发送格式化字符串 (printf 风格)
 * @param format 格式化字符串，支持标准 printf 格式说明符
 * @param ...    可变参数列表，与 format 中的格式说明符对应
 * @return HAL_OK: 数据已写入发送队列；HAL_BUSY: 队列已满；HAL_ERROR: 格式化失败或内容过长。
 * @details 仅在 DEBUG 宏定义为 1 时格式化并提交数据。
 *          UART 模块复制数据到内部队列，并在发送完成回调中自动启动下一条发送。
 */
HAL_StatusTypeDef Debug_Printf(const char *format, ...) {
    // 只有当 DEBUG 宏定义为 1 时才执行
#if defined(DEBUG) && DEBUG == 1
    static char uart1_tx_data[DEBUG_PRINTF_BUFFER_SIZE] = {0};
    va_list args;
    // 初始化可变参数列表
    va_start(args, format);
    // 将格式化字符串写入缓冲区，防止溢出
    int len = vsnprintf(uart1_tx_data, DEBUG_PRINTF_BUFFER_SIZE, format, args);
    // 结束可变参数列表的处理
    va_end(args);

    // 如果长度有效且未超出缓冲区大小，则通过 DMA 发送数据
    if (len > 0 && len < DEBUG_PRINTF_BUFFER_SIZE) {
        return UART1_Send((const uint8_t *)uart1_tx_data, (uint16_t)len);
    }
    return HAL_ERROR;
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
    #if defined(DEBUG) && DEBUG == 1
    return uart1_rx_flag;
    #endif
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
    #if defined(DEBUG) && DEBUG == 1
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
#endif
}
