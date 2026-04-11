/**
 * @file       : UI.c
 * @brief      : UI 应用主控制模块
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件负责 UI 系统的初始化与任务调度。
 *               包含窗口管理器的初始化、默认窗口的注册以及主循环更新逻辑。
 */
#include "UI.h"
#include "UI_Window.h"
#include "Menu.h"
#include "FunctionNotFound.h"
#include "OLED.h"

/** 全局窗口管理器实例 */
Window_Manager_Type g_WindowManager;

/**
 * @brief UI 系统初始化
 * @note  依次初始化 OLED、窗口管理器及各功能窗口，并默认进入主菜单
 */
void UI_Init() {
    OLED_Init();                  // 初始化 OLED 显示屏
    WM_Init(&g_WindowManager);    // 初始化窗口管理器
    Window_FuncNotFound_Init();   // 初始化“功能未找到”窗口
    Window_MainMenu_Init();       // 初始化主菜单窗口
    Window_GameMenu_Init();       // 初始化游戏菜单窗口

    // 压入主菜单窗口作为初始界面
    WM_Push(&g_WindowManager, &Window_MainMenu);
}

/**
 * @brief UI 主任务循环
 * @note  需在主循环中周期性调用，负责处理按键输入与界面刷新
 */
void UI_Task() {
    // 更新当前窗口状态（包括按键处理、逻辑更新及屏幕绘制）
    WM_Update(&g_WindowManager);
}