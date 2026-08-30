/**
 * @file       : OLED.h
 * @brief      : OLED 影子显存层接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件声明模块层的 OLED 接口，把按页写入的屏幕包装成按像素读写。
 *
 *               【接口说明】
 *               OLED_Init      : 初始化底层 SSD1306。
 *               OLED_DrawPixel : 修改影子显存中的单个像素，不产生 SPI 通信。
 *               OLED_Clear     : 清空影子显存，同样不立即生效。
 *               OLED_Update    : 将整块显存一次性刷新到屏幕。
 *
 *               绘制与清屏后必须调用 OLED_Update 才会显示。
 *               显存占用与坐标换算规则见 OLED.c 文件头。
 */
#ifndef __OLED_H
#define __OLED_H
#include <stdint.h>


void OLED_Init();
void OLED_Clear();
void OLED_Update();


//绘制
void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t value);

#endif