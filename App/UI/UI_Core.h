#ifndef __UI_CORE_H
#define __UI_CORE_H


void UI_Clear();
void UI_Update();
void UI_DrawPixel(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t value);
#endif