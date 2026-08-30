/**
 * @file       : UI_Core.c
 * @brief      : UI 核心功能实现
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件是应用层与模块层之间唯一的桥梁，UI 库的全部绘制最终都收敛到此处。
 *
 *               【职责】
 *               - UI_Clear / UI_Update : 转发到模块层的显存清空与刷新。
 *               - UI_DrawPixel         : 唯一的像素落点，负责窗口裁剪判定。
 *
 *               【移植说明】
 *               若要将本 UI 库移植到其他屏幕，原则上只需重写本文件的三个函数，
 *               把 OLED_xxx 换成目标平台的接口即可，上层图形与控件代码无需改动。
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


