/**
 * @file       : uart_config.c
 * @brief      : UART 通信配置与驱动模块
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件提供 USART1 的 DMA 接收与发送配置。
 *               实现了基于空闲中断的不定长数据接收，以及发送完成状态管理。
 */
#include "uart_config.h"
#include <stdbool.h>
#include "usart.h"

/* UART1 全局变量定义 */
char uart1_rx_data[10] = {0};   /**< UART1 接收数据缓冲区，最大长度10字节 */
bool uart1_rx_flag = false;     /**< UART1 接收完成标志位
                                 *   - false: 无新数据或数据已被读取
                                 *   - true: 接收到新数据，待主程序处理
                                 *   @note 仅在接收回调中置位，主程序读取后需手动清零
                                 */
bool uart1_tx_flag = true;      /**< UART1 发送状态标志位
                                 *   - true: 发送空闲/完成，可以发起新的发送
                                 *   - false: 正在发送中
                                 *   @note 仅在发送完成回调中置位，发起发送前应检查此标志
                                 */

/**
 * @brief  UART 接收事件回调函数 (DMA + 空闲中断模式)
 * @note   当 UART 通过 DMA 接收到数据或总线进入空闲状态时由 HAL 库自动调用
 * @param  huart: UART 句柄指针，用于判断是哪个 UART 实例触发中断
 * @param  Size: 本次接收到的实际数据长度 (字节)
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
    if (huart->Instance == USART1)
    {
        // 1. 重新启动 DMA 空闲中断接收，准备接收下一帧不定长数据
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t*)uart1_rx_data, sizeof(uart1_rx_data));

        // 2. 关闭 DMA 传输过半中断 (Half Transfer Interrupt)
        //    HAL 库默认开启 HT 中断，但在不定长接收场景中通常只需要关注完整接收或空闲中断，
        //    禁用 HT 可减少不必要的中断开销。
        __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT);

        // 3. 置位接收完成标志，通知主程序有新数据到达
        uart1_rx_flag = true;
    }
}

/**
 * @brief  UART 发送完成回调函数
 * @note   当 UART 完成一帧数据的发送后由 HAL 库自动调用
 * @param  huart: UART 句柄指针，用于判断是哪个 UART 实例触发中断
 */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == huart1.Instance) {
        // 置位发送完成标志，表示当前发送任务结束，总线空闲
        uart1_tx_flag = true;
    }
}