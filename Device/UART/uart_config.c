/**
 * @file       : uart_config.c
 * @brief      : UART 通信配置与驱动模块
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件提供 USART1 的 DMA 接收与发送配置。
 *               实现了基于空闲中断的不定长数据接收，以及 DMA 发送队列。
 */
#include "uart_config.h"
#include <stdbool.h>
#include <string.h>
#include "usart.h"

/* UART1 接收数据 */
char uart1_rx_data[UART1_RX_BUFFER_SIZE] = {0};
bool uart1_rx_flag = false;     /**< UART1 接收完成标志位
                                 *   - false: 无新数据或数据已被读取
                                 *   - true: 接收到新数据，待主程序处理
                                 *   @note 仅在接收回调中置位，主程序读取后需手动清零
                                 */
//发送项结构体
typedef struct {
    uint8_t data[UART1_TX_ITEM_SIZE];
    uint16_t length;
} uart1_tx_item_t;

static uart1_tx_item_t uart1_tx_queue[UART1_TX_QUEUE_DEPTH]; //发送队列
static volatile uint8_t uart1_tx_head; //发送头
static volatile uint8_t uart1_tx_tail; //发送尾
static volatile uint8_t uart1_tx_count; //发送计数
static volatile bool uart1_tx_busy; //忙标志位

//进入临界区
static uint32_t UART1_TxEnterCritical(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
//退出临界区
static void UART1_TxExitCritical(uint32_t primask)
{
    __set_PRIMASK(primask);
}

static HAL_StatusTypeDef UART1_StartNextLocked(void)
{
    HAL_StatusTypeDef status;

    if (uart1_tx_busy || uart1_tx_count == 0U) {
        return HAL_OK;
    }

    status = HAL_UART_Transmit_DMA(&huart1,
                                   uart1_tx_queue[uart1_tx_tail].data,
                                   uart1_tx_queue[uart1_tx_tail].length);
    if (status == HAL_OK) {
        uart1_tx_busy = true;
    }
    return status;
}

void UART1_TxInit(void)
{
    uint32_t primask = UART1_TxEnterCritical();

    uart1_tx_head = 0U;
    uart1_tx_tail = 0U;
    uart1_tx_count = 0U;
    uart1_tx_busy = false;

    UART1_TxExitCritical(primask);
}

HAL_StatusTypeDef UART1_Send(const uint8_t *data, uint16_t length)
{
    uint32_t primask;
    HAL_StatusTypeDef status;

    if (data == NULL || length == 0U || length > UART1_TX_ITEM_SIZE) {
        return HAL_ERROR;
    }

    primask = UART1_TxEnterCritical();
    if (uart1_tx_count >= UART1_TX_QUEUE_DEPTH) {
        UART1_TxExitCritical(primask);
        return HAL_BUSY;
    }

    memcpy(uart1_tx_queue[uart1_tx_head].data, data, length);
    uart1_tx_queue[uart1_tx_head].length = length;
    uart1_tx_head = (uint8_t)((uart1_tx_head + 1U) % UART1_TX_QUEUE_DEPTH);
    uart1_tx_count++;

    status = UART1_StartNextLocked();
    UART1_TxExitCritical(primask);
    return status;
}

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
        uint32_t primask = UART1_TxEnterCritical();

        uart1_tx_tail = (uint8_t)((uart1_tx_tail + 1U) % UART1_TX_QUEUE_DEPTH);
        uart1_tx_count--;
        uart1_tx_busy = false;
        (void)UART1_StartNextLocked();

        UART1_TxExitCritical(primask);
    }
}
