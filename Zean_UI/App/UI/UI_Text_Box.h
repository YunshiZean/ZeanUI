/**
 * @file       : UI_Text_Box.h
 * @brief      : UI 文本框类型定义与文本绘制接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件定义文本框结构体，并声明字符、字符串、文本框三级绘制接口。
 *
 *               【UI_Text_Box_Type 字段】
 *               text       : 文本内容，以 '\0' 结尾。
 *               interval   : 文本与边框的间距（像素）。
 *               inverse    : 是否反色显示，菜单中用于表示光标选中。
 *               frame      : 是否绘制外边框，0 为不绘制。
 *               nextWindow : 该项对应的目标窗口，供菜单跳转使用，可为 NULL。
 *               font       : 文本所用字体。
 *
 *               尺寸计算规则与层次关系见 UI_Text_Box.c 文件头。
 */
#ifndef __UI_TEXT_BOX_H
#define __UI_TEXT_BOX_H
#include <stdint.h>
#include "Font.h"
#include "UI_Window.h"


typedef struct {
    uint8_t* text; //文本框的文本
    uint8_t interval; //文本和边框的间隔
    uint8_t inverse; //是否反色（用作光标选择选择）
    uint8_t frame;
    Window_Type* nextWindow; //指向的功能
    Font_Type* font; //文本的字体
} UI_Text_Box_Type;




void UI_DrawChar(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, char ch, const Font_Type *font,uint8_t inverse);
void UI_DrawString(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, const uint8_t* str, const Font_Type *font,uint8_t inverse);
void UI_DrawTextBox(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy,UI_Text_Box_Type* text_box);

#endif