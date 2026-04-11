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