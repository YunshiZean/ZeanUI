/**
 * @file       : UI.c
 * @brief      : UI 应用主控制模块
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件是整个 UI 库对外的入口，使用者通常只需和这两个函数打交道。
 *
 *               【职责】
 *               - UI_Init : 初始化 OLED 与全局窗口管理器 g_WindowManager。
 *               - UI_Task : 在主循环中周期调用，驱动当前窗口的更新与重绘。
 *
 *               【使用说明】
 *               本库不预设任何界面，UI_Init 中没有压入初始窗口。
 *               使用者需自行定义主入口窗口，并在 UI_Init 内用 WM_Push 压栈，
 *               否则 UI_Task 因窗口栈为空而不做任何绘制（屏幕保持空白）。
 */
#include "UI.h"
#include "UI_Window.h"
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

    //你需要自己定义一个主入口，按照示例给出的样子
    // // 压入主菜单窗口作为初始界面
    // WM_Push(&g_WindowManager, &Window_MainMenu);
}

/**
 * @brief UI 主任务循环
 * @note  需在主循环中周期性调用，负责处理按键输入与界面刷新
 */
void UI_Task() {
    // 更新当前窗口状态（包括按键处理、逻辑更新及屏幕绘制）
    WM_Update(&g_WindowManager);
}