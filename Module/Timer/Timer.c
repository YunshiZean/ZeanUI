/**
 * @file      : Timer.c
 * @brief     : 定时器模块驱动实现，用于FPS统计等时间相关功能
 * @author    : Zean
 * @date      : 2026/04/11
 * @version   : 1.0
 * @note      : 该文件基于STM32 HAL库定时器中断实现毫秒级计数及FPS统计功能。
 */

#include "Debug.h"
#include "main.h"
#include "tim.h"
#include "public.h"

static uint16_t Timer_Count = 0; /**< 定时器中断计数器，用于累计毫秒数 */
uint16_t FPS = 0;                /**< 每秒帧数统计变量 */

/**
 * @brief 定时器初始化函数
 * @note  启动TIM3定时器并开启中断
 */
void Timer_Init() {
    HAL_TIM_Base_Start_IT(&htim3);
    Debug_Printf("Timer Start!");
}

/**
 * @brief 定时器周期 elapsed 回调函数
 * @param htim 定时器句柄指针
 * @note  每1ms触发一次中断，累计1000次（即1秒）后打印FPS并重置计数器
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == htim3.Instance) {
        Timer_Count++;
        if (Timer_Count == 1000) {
            Debug_Printf("FPS: %d", FPS);
            FPS = 0;
            Timer_Count = 0;
        }
    }
}