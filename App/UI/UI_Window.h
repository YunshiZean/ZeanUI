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