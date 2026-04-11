/**
 * @file       : Delay.c
 * @brief      : 延时驱动模块
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件提供基于硬件定时器的精确延时功能。
 *               使用 TIM4 作为时基，实现微秒(us)和毫秒(ms)级延时。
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