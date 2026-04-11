#ifndef __UI_GRAPHIC_H
#define __UI_GRAPHIC_H
#include <stdint.h>

void UI_DrawPixel(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t value);
void UI_DrawHLine(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t w, uint8_t color);
void UI_DrawVLine(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t h, uint8_t color);
void UI_DrawLine(int8_t x0, int8_t y0, uint8_t x1, uint8_t y1, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t color);
void UI_DrawCircle(int8_t xc, int8_t yc, int8_t r, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t color);
void UI_FillCircle(int8_t xc, int8_t yc, uint8_t r, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t color);
void UI_DrawRect(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t w, uint8_t h, uint8_t color);
void UI_FillRect(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t w, uint8_t h, uint8_t color);
void UI_DrawBitmap(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, const uint8_t* bmp, uint16_t size, uint8_t w, uint8_t h,uint8_t inverse);
#endif