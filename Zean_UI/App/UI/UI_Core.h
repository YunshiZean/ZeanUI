/**
 * @file       : UI_Core.h
 * @brief      : UI 核心功能接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件声明应用层与模块层之间的桥梁接口：清屏、刷新与带裁剪的像素绘制。
 *               UI_DrawPixel 是整个 UI 库唯一的像素落点，移植时重写此三者即可。
 *
 *               【依赖】
 *               本头文件使用了 int8_t / uint8_t，但未自行包含 <stdint.h>，
 *               包含方需确保在此之前已引入 stdint.h。
 */
#ifndef __UI_CORE_H
#define __UI_CORE_H


void UI_Clear();
void UI_Update();
void UI_DrawPixel(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t value);
#endif