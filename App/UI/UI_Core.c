/**
 * @file       : UI_Core.c
 * @brief      : UI 核心功能实现
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件提供 UI 系统的核心基础功能。
 *               包含屏幕清除、刷新以及带窗口裁剪限制的像素点绘制接口。
 */
#include "OLED.h"




/**
 * @brief 清除屏幕显示内容
 * @note 调用底层 OLED 清除接口
 */
void UI_Clear() {
    OLED_Clear();
}

/**
 * @brief 更新屏幕显示
 * @note 将显存数据刷新到 OLED 屏幕
 */
void UI_Update() {
    OLED_Update();
}

/**
 * @brief 在指定窗口范围内绘制一个像素点
 * @param x             目标 x 坐标
 * @param y             目标 y 坐标
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param value         像素值，0 表示灭，非 0 表示亮
 * @note 如果坐标超出窗口范围，则不执行绘制
 */
void UI_DrawPixel(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t value) {
    // 检查坐标是否在指定的窗口范围内
    if (x > window_endx || y > window_endy || x < window_startx || y < window_starty) {
        return;
    }
    // 调用底层 OLED 绘制像素点接口
    OLED_DrawPixel(x, y, value);
}


