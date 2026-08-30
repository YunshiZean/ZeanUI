/**
 * @file       : UI.h
 * @brief      : UI 应用主控制模块接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件是 UI 库对外的总入口头文件，使用者只需包含此文件即可启动 UI。
 *               对外暴露全局窗口管理器 g_WindowManager 及初始化与任务两个函数。
 *               具体职责与使用注意事项见 UI.c 文件头。
 */
#ifndef __UI_H
#define __UI_H
#include "UI_Window.h"



// 全局窗口管理器
extern Window_Manager_Type g_WindowManager;

void UI_Init();
void UI_Task();
#endif