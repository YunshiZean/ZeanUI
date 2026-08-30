/**
 * @file       : Delay.h
 * @brief      : 延时模块接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件声明基于 TIM4 的阻塞式精确延时接口。
 *
 *               【接口说明】
 *               Delay_Init : 启动 TIM4，使用延时功能前必须调用一次。
 *               Delay_us   : 微秒级延时，参数上限 65535。
 *               Delay_ms   : 毫秒级延时，参数上限 65535。
 *
 *               两者均为阻塞延时，不应在中断中使用。
 *               时基配置要求（TIM4 需为 1MHz）见 Delay.c 文件头。
 */
#ifndef __DELAY_H
#define __DELAY_H
#include <stdint.h>

void Delay_Init();
void Delay_us(uint16_t us);
void Delay_ms(uint16_t ms);

#endif