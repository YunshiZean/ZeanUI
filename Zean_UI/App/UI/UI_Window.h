/**
 * @file       : UI_Window.h
 * @brief      : UI 窗口类型定义与窗口管理器接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件定义窗口相关数据结构，并声明栈式窗口管理器 API。
 *
 *               【类型说明】
 *               Title_type          : 窗口标题，含文本与字体。
 *               Window_Frame_Type   : 窗口边框，含起点坐标、宽高及标题指针（可为 NULL）。
 *               Window_Type         : 窗口本体，绑定边框与主体绘制回调 body_function。
 *               Window_Manager_Type : 窗口管理器，内含窗口指针栈与栈顶索引。
 *
 *               【栈深度】
 *               窗口栈固定为 10 层，如需更深层级需同步修改 windows 数组大小
 *               及 UI_Window.c 中 WM_Init / WM_Push 内的判定常量。
 *
 *               【主体回调】
 *               body_function 接收内容区起点与裁剪范围六个参数，
 *               使用者在其中自由绘制窗口内容，越界部分自动丢弃。
 */
#ifndef __UI_WINDOW_H
#define __UI_WINDOW_H
#include <stdint.h>
#include "Font.h"


typedef struct {
    uint8_t* text; //文本框的文本
    Font_Type* font; //文本的字体
}Title_type;

typedef struct {
    int8_t start_x;
    int8_t start_y;
    int8_t width;
    int8_t height;
    Title_type *title;
}Window_Frame_Type;

typedef struct {
    Window_Frame_Type* frame;
    void (*body_function)(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy);
} Window_Type;

// 窗口管理器 - 使用栈结构管理窗口层级
typedef struct {
    Window_Type* windows[10];  // 窗口栈，最多10层
    uint8_t top;                // 栈顶指针
}Window_Manager_Type;

// 窗口管理器API
void WM_Init(Window_Manager_Type* wm);
void WM_Push(Window_Manager_Type* wm, Window_Type* window);  // 压入新窗口
void WM_Pop(Window_Manager_Type* wm);                         // 弹出当前窗口
Window_Type* WM_Current(Window_Manager_Type* wm);             // 获取当前窗口
uint8_t WM_Depth(Window_Manager_Type* wm);                    // 获取当前深度
void WM_Update(Window_Manager_Type* wm);                      // 更新当前窗口（在主循环中调用）

void UI_DrawWindow(Window_Type* window);

#endif