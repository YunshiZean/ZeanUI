/**
 * @file       : uart_config.c
 * @brief      : UART 通信配置与驱动模块
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件提供 USART1 的 DMA 收发驱动，是 Debug 模块的底层支撑。
 *
 *               【接收】
 *               基于 HAL_UARTEx_ReceiveToIdle_DMA 的空闲中断接收不定长数据，
 *               并关闭传输过半中断以减少无谓开销。收到整帧后置位 uart1_rx_flag。
 *               接收为单缓冲，主程序需及时取走数据。
 *
 *               【发送】
 *               采用深度 UART1_TX_QUEUE_DEPTH 的环形队列 + DMA 异步发送。
 *               UART1_Send 把数据拷贝入队后立即返回，调用方无需保持缓冲区生命周期；
 *               DMA 空闲时立刻启动传输，否则由发送完成回调自动接续下一帧。
 *               队列满时返回 HAL_BUSY，由调用方决定重试或丢弃，绝不覆盖未发出的数据。
 *
 *               【并发安全】
 *               队列索引与忙标志会被主程序和中断同时访问，
 *               故所有队列操作均用 PRIMASK 临界区保护，且支持嵌套。
 *
 *               【使用前提】
 *               需先调用 UART1_TxInit 初始化发送队列。
 */
#include "uart_config.h"
#include <stdbool.h>
#include <string.h>
#include "usart.h"

/**< UART1 接收缓冲区，由 DMA 直接填充
 *   @note 单缓冲设计，主程序需在下一帧到来前完成处理，否则数据会被覆盖
 */
char uart1_rx_data[UART1_RX_BUFFER_SIZE] = {0};
bool uart1_rx_flag = false;     /**< UART1 接收完成标志位
                                 *   - false: 无新数据或数据已被读取
                                 *   - true: 接收到新数据，待主程序处理
                                 *   @note 仅在接收回调中置位，主程序读取后需手动清零
                                 */
/**
 * @brief  UART1 发送队列项
 * @note   每项持有一份数据副本，因此 UART1_Send 返回后调用方即可复用自己的缓冲区
 */
typedef struct {
    uint8_t data[UART1_TX_ITEM_SIZE];   /**< 数据副本缓冲区 */
    uint16_t length;                    /**< 本项有效数据长度 (字节) */
} uart1_tx_item_t;

static uart1_tx_item_t uart1_tx_queue[UART1_TX_QUEUE_DEPTH];    /**< 发送环形队列 */
static volatile uint8_t uart1_tx_head;      /**< 写索引，入队时后移 */
static volatile uint8_t uart1_tx_tail;      /**< 读索引，发送完成后后移，指向正在发送的项 */
static volatile uint8_t uart1_tx_count;     /**< 队列中待发送项数 (含正在发送的一项) */
static volatile bool uart1_tx_busy;         /**< DMA 忙标志，true 表示有一帧正在传输 */

/**
 * @brief  进入临界区 (关中断)
 * @note   队列索引与忙标志会被主程序和发送完成中断同时访问，必须互斥保护
 * @return 进入前的 PRIMASK 值，退出临界区时需原样传回
 */
static uint32_t UART1_TxEnterCritical(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

/**
 * @brief  退出临界区 (恢复中断使能状态)
 * @param  primask: UART1_TxEnterCritical 的返回值
 * @note   恢复原值而非直接开中断，以支持临界区嵌套
 */
static void UART1_TxExitCritical(uint32_t primask)
{
    __set_PRIMASK(primask);
}

/**
 * @brief  若 DMA 空闲且队列非空，则启动队首一帧的 DMA 发送
 * @note   函数名后缀 Locked 表示内部不做互斥，调用方必须已处于临界区中
 * @return HAL 状态
 *         - HAL_OK: 已启动发送，或当前无需启动 (DMA 忙 / 队列为空)
 *         - 其他值: HAL_UART_Transmit_DMA 的错误码，此时忙标志保持 false
 */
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

/**
 * @brief  初始化 UART1 发送队列
 * @note   清空队列并复位忙标志，需在首次调用 UART1_Send 之前执行一次
 */
void UART1_TxInit(void)
{
    uint32_t primask = UART1_TxEnterCritical();

    uart1_tx_head = 0U;
    uart1_tx_tail = 0U;
    uart1_tx_count = 0U;
    uart1_tx_busy = false;

    UART1_TxExitCritical(primask);
}

/**
 * @brief  将一帧数据放入发送队列，异步通过 DMA 发出
 * @param  data:   待发送数据指针，内部会拷贝一份，调用方无需保持其生命周期
 * @param  length: 数据长度 (字节)，取值范围 1 ~ UART1_TX_ITEM_SIZE
 * @return HAL 状态
 *         - HAL_OK:    已入队 (可能已立即启动发送，也可能排在队列中等待)
 *         - HAL_ERROR: 参数非法 (空指针 / 长度为 0 / 超过单项容量)
 *         - HAL_BUSY:  队列已满，数据未入队，需由调用方决定重试或丢弃
 * @note   非阻塞。若数据长度超过 UART1_TX_ITEM_SIZE，需调用方自行分片
 */
HAL_StatusTypeDef UART1_Send(const uint8_t *data, uint16_t length)
{
    uint32_t primask;
    HAL_StatusTypeDef status;

    /* 1. 参数校验，避免越界拷贝 */
    if (data == NULL || length == 0U || length > UART1_TX_ITEM_SIZE) {
        return HAL_ERROR;
    }

    primask = UART1_TxEnterCritical();

    /* 2. 队列满则直接返回，不覆盖尚未发出的数据 */
    if (uart1_tx_count >= UART1_TX_QUEUE_DEPTH) {
        UART1_TxExitCritical(primask);
        return HAL_BUSY;
    }

    /* 3. 拷贝到队尾并推进写索引 */
    memcpy(uart1_tx_queue[uart1_tx_head].data, data, length);
    uart1_tx_queue[uart1_tx_head].length = length;
    uart1_tx_head = (uint8_t)((uart1_tx_head + 1U) % UART1_TX_QUEUE_DEPTH);
    uart1_tx_count++;

    /* 4. DMA 空闲时立即发送；否则由发送完成中断接续 */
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
 * @note   当 UART 完成一帧数据的发送后由 HAL 库自动调用。
 *         在此出队已发送项并接续发送下一项，构成队列的自动流转
 * @param  huart: UART 句柄指针，用于判断是哪个 UART 实例触发中断
 */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == huart1.Instance) {
        uint32_t primask = UART1_TxEnterCritical();

        /* 1. 已发送项出队 */
        uart1_tx_tail = (uint8_t)((uart1_tx_tail + 1U) % UART1_TX_QUEUE_DEPTH);
        uart1_tx_count--;

        /* 2. 释放 DMA 并接续下一帧，队列为空时自然停止 */
        uart1_tx_busy = false;
        (void)UART1_StartNextLocked();

        UART1_TxExitCritical(primask);
    }
}
