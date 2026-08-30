/**
 * @file       : Delay.c
 * @brief      : 延时驱动模块
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件基于硬件定时器提供阻塞式精确延时，供各层公共使用。
 *
 *               【时基要求】
 *               使用 TIM4 作为计数源，需在 CubeMX 中将其配置为 1MHz
 *               （72MHz 主频下预分频取 71），即一个计数周期恰为 1us。
 *               使用前必须先调用 Delay_Init 启动定时器。
 *
 *               【接口】
 *               Delay_us : 直接轮询 CNT 实现微秒延时，最大 65535us。
 *               Delay_ms : 循环调用 Delay_us(1000) 实现毫秒延时。
 *
 *               【注意】
 *               两者均为阻塞延时，期间 CPU 空转，不适合在中断中使用。
 */
#include "Delay.h"
#include <stdint.h>
#include "main.h"
#include "tim.h"

/*
 * 延时模块配置
 * 使用 TIM4 定时器作为延时基准
 * 假设定时器时钟配置为 1MHz (即每个计数周期为 1us)
 */
#define Delay_TIM TIM4

/**
 * @brief 初始化延时模块
 * @note 启动 TIM4 定时器
 */
void Delay_Init(void) {
    HAL_TIM_Base_Start(&htim4);
}

/**
 * @brief 微秒级延时
 * @param us 延时的微秒数
 * @note 直接读取定时器计数器值实现阻塞延时
 */
void Delay_us(uint16_t us) {
    Delay_TIM->CNT = 0;
    while (Delay_TIM->CNT < us) {}
}

/**
 * @brief 毫秒级延时
 * @param ms 延时的毫秒数
 * @note 通过循环调用 Delay_us 实现
 */
void Delay_ms(uint16_t ms) {
    for (uint16_t i = 0; i < ms; i++) {
        Delay_us(1000);
    }
}