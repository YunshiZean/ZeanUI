/**
 * @file       : Debug.h
 * @brief      : 调试模块接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件声明基于 UART1 的调试收发接口。
 *
 *               【接口说明】
 *               Debug_Init        : 初始化发送队列并启动 DMA 空闲中断接收。
 *               Debug_Printf      : printf 风格异步日志输出，返回入队结果。
 *               Debug_Input_Check : 查询是否有新接收帧，不清除标志。
 *               Debug_Get_Message : 取回接收数据到用户缓冲区，成功后清除标志。
 *
 *               【开关】
 *               Debug_Printf 仅在 DEBUG 宏定义为 1 时实际输出，
 *               关闭时为空实现并返回 HAL_OK，不占运行开销。
 *
 *               收发缓冲策略与长度限制见 Debug.c 文件头。
 */
#ifndef __DEBUG_H
#define __DEBUG_H
#include "main.h"
#include <stdbool.h>
#include <stdint.h>

void Debug_Init();
HAL_StatusTypeDef Debug_Printf(const char *format, ...);
bool Debug_Input_Check();
bool Debug_Get_Message(char* buffer, uint16_t len);
#endif
