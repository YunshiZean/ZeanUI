/**
 * @file       : FunctionNotFound.c
 * @brief      : "Function Not Found" 错误提示窗口实现
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件实现了当用户请求的功能未找到时显示的错误提示窗口。
 *               包含窗口标题、框架及主体内容的初始化与绘制逻辑。
 *               支持通过 Key3 按键返回上一级菜单。
 */
#include "key.h"
#include "UI.h"
#include "UI_Text_Box.h"
#include "UI_Window.h"

/* 全局变量定义: 标题、窗口框架及窗口实例 */
Title_type Title_FunctionNotFound;              /**< 错误提示窗口的标题对象 */
Window_Frame_Type Window_Frame_FunctionNotFound;/**< 错误提示窗口的框架配置 */
Window_Type Window_FuncNotFound;                /**< 错误提示窗口的实例对象 */

/**
 * @brief  绘制 "Function Not Found" 窗口的主体内容并处理按键事件
 * @param  x: 当前绘制起始 X 坐标 (相对窗口内容区)
 * @param  y: 当前绘制起始 Y 坐标 (相对窗口内容区)
 * @param  window_startx: 窗口内容区域起始 X 坐标 (绝对坐标)
 * @param  window_starty: 窗口内容区域起始 Y 坐标 (绝对坐标)
 * @param  window_endx:   窗口内容区域结束 X 坐标 (绝对坐标)
 * @param  window_endy:   窗口内容区域结束 Y 坐标 (绝对坐标)
 * @note   在指定区域绘制错误提示信息，并检测 Key3 按键以弹出当前窗口
 */
void FunctionNotFound_body(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy) {
    /* 绘制错误提示字符串 */
    UI_DrawString(x, y, window_startx, window_starty, window_endx, window_endy, (const uint8_t *)"Function not found!", &Font_6x8, 0);

    /* 检测 Key3 按键，若按下则返回上一级窗口 */
    if (key_read(Key3_GPIO_Port, Key3_Pin)) {
        WM_Pop(&g_WindowManager);  // 弹出当前窗口，返回上一级
    }
}

/**
 * @brief  初始化 "Function Not Found" 窗口及其组件
 * @note   配置窗口标题文本、字体、窗口位置、尺寸及回调函数
 */
void Window_FuncNotFound_Init() {
    /* 配置标题属性 */
    Title_FunctionNotFound.text = "Error!";       /**< 设置标题文本 */
    Title_FunctionNotFound.font = &Font_6x8;      /**< 设置标题字体 */

    /* 配置窗口框架属性 */
    Window_Frame_FunctionNotFound.start_x = 0;    /**< 窗口起始 X 坐标 */
    Window_Frame_FunctionNotFound.start_y = 0;    /**< 窗口起始 Y 坐标 */
    Window_Frame_FunctionNotFound.width = 128;    /**< 窗口宽度 */
    Window_Frame_FunctionNotFound.height = 64;    /**< 窗口高度 */
    Window_Frame_FunctionNotFound.title = &Title_FunctionNotFound; /**< 关联标题对象 */

    /* 配置窗口实例属性 */
    Window_FuncNotFound.frame = &Window_Frame_FunctionNotFound;    /**< 关联窗口框架 */
    Window_FuncNotFound.body_function = FunctionNotFound_body;     /**< 注册窗口主体绘制回调 */
}