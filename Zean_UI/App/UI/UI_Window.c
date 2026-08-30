/**
 * @file       : UI_Window.c
 * @brief      : UI 窗口管理与绘制模块
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件提供窗口管理器（Window Manager）与窗口绘制两部分功能。
 *
 *               【窗口管理器】
 *               以栈结构管理窗口层级，栈顶即当前活动窗口，最大深度 10 层。
 *               WM_Push 进入子界面，WM_Pop 返回上一级，天然形成界面的前进/后退。
 *               栈满时 Push 被忽略、栈空时 Pop 被忽略，均不会越界。
 *
 *               【窗口绘制】
 *               UI_DrawWindow 按 边框 -> 标题 -> 分割线 -> 主体 的顺序绘制，
 *               并逐层向内收缩可绘制区域，最终把裁剪范围交给 body_function 回调。
 *               主体内容由使用者在回调中自由绘制，超出裁剪区的部分会被自动丢弃。
 */
#include "UI_Window.h"
#include <stddef.h>
#include "UI_Text_Box.h"
#include "UI_Core.h"
#include "UI_Graphic.h"

/**
 * @brief 初始化窗口管理器
 * @param wm 窗口管理器指针
 * @note 将栈顶指针重置为0，并清空所有窗口槽位
 */
void WM_Init(Window_Manager_Type* wm) {
    if (wm == NULL) return;
    wm->top = 0;
    for (uint8_t i = 0; i < 10; i++) {
        wm->windows[i] = NULL;
    }
}

/**
 * @brief 将窗口压入栈中（显示新窗口）
 * @param wm 窗口管理器指针
 * @param window 待显示的窗口指针
 * @note 如果栈已满（达到最大深度10），则忽略操作以防止溢出
 */
void WM_Push(Window_Manager_Type* wm, Window_Type* window) {
    if (wm == NULL || window == NULL) return;
    if (wm->top >= 10) return;  // 栈满，防止溢出
    wm->windows[wm->top] = window;
    wm->top++;
}

/**
 * @brief 从栈中弹出当前窗口（关闭当前窗口）
 * @param wm 窗口管理器指针
 * @note 如果栈为空，则忽略操作
 */
void WM_Pop(Window_Manager_Type* wm) {
    if (wm == NULL || wm->top == 0) return;
    wm->top--;
    wm->windows[wm->top] = NULL;
}

/**
 * @brief 获取当前栈顶的窗口（当前活动窗口）
 * @param wm 窗口管理器指针
 * @return 当前活动窗口指针，若栈为空则返回 NULL
 */
Window_Type* WM_Current(Window_Manager_Type* wm) {
    if (wm == NULL || wm->top == 0) return NULL;
    return wm->windows[wm->top - 1];
}

/**
 * @brief 获取当前窗口栈的深度
 * @param wm 窗口管理器指针
 * @return 当前栈中的窗口数量
 */
uint8_t WM_Depth(Window_Manager_Type* wm) {
    if (wm == NULL) return 0;
    return wm->top;
}

/**
 * @brief 更新当前窗口显示
 * @param wm 窗口管理器指针
 * @note 清除屏幕，绘制当前顶层窗口，并刷新显示缓冲区
 */
void WM_Update(Window_Manager_Type* wm) {
    if (wm == NULL || wm->top == 0) return;
    Window_Type* currentWindow = wm->windows[wm->top - 1];
    if (currentWindow != NULL) {
        UI_Clear();
        UI_DrawWindow(currentWindow);
        UI_Update();
    }
}

/**
 * @brief 绘制单个窗口及其内容
 * @param window 待绘制的窗口指针
 * @note 绘制顺序：边框 -> 标题(如果有) -> 分割线 -> 主体内容
 *       内部使用局部坐标进行裁剪绘制
 */
void UI_DrawWindow(Window_Type* window) {
    if (window == NULL) {
        return;
    }

    // 初始化绘制起始坐标和结束坐标
    int8_t current_x = window->frame->start_x;
    int8_t currnt_y = window->frame->start_y;
    uint8_t window_endx = window->frame->start_x + window->frame->width - 1;
    uint8_t window_endy = window->frame->start_y + window->frame->height - 1;

    // 1. 绘制窗口边框
    UI_DrawRect(current_x, currnt_y, window->frame->start_x, window->frame->start_y, window_endx, window_endy, window->frame->width, window->frame->height, 1);

    // 调整内部内容绘制区域（向内收缩）
    current_x += 1;
    currnt_y += 2; // 字库顶部无空格，为避免粘连，额外增加一行间距
    window_endx -= 2;
    window_endy -= 2;

    // 2. 绘制窗口标题（如果存在）
    if (window->frame->title != NULL) {
        UI_DrawString(current_x, currnt_y, window->frame->start_x, window->frame->start_y, window_endx, window_endy, window->frame->title->text, window->frame->title->font, 0);

        // 更新Y坐标至标题下方
        currnt_y += window->frame->title->font->size.height + 1;

        // 绘制标题下方的分隔横线
        UI_DrawHLine(current_x, currnt_y, window->frame->start_x, window->frame->start_y, window_endx, window_endy, window->frame->width, 1);

        // 分隔线与主体内容之间的间距
        currnt_y += 2;
    }

    // 3. 调用窗口主体内容绘制回调函数
    // 传入更新后的坐标及裁剪区域
    window->body_function(current_x + 1, currnt_y, window->frame->start_x, window->frame->start_y, window_endx, window_endy);
}
