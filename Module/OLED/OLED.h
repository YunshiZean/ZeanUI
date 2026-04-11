#ifndef __OLED_H
#define __OLED_H
#include <stdint.h>


void OLED_Init();
void OLED_Clear();
void OLED_Update();


//绘制
void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t value);

#endif