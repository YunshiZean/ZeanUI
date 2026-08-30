/**
 * @file       : UI_Text_Box.c
 * @brief      : UI 文本框绘制模块
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件提供从字符到文本框的三级文本绘制能力。
 *
 *               【层次关系】
 *               UI_DrawChar    : 取出字模并交给 UI_DrawBitmap 绘制单个字符。
 *               UI_DrawString  : 按字体宽度依次排布，绘制以 '\0' 结尾的字符串。
 *               UI_DrawTextBox : 在字符串外侧绘制可选边框与内边距，构成完整控件。
 *
 *               【文本框尺寸】
 *               宽 = 文本长度 * 字宽 + 2 + 2 * interval
 *               高 = 字高 + 2 + 2 * interval
 *               其中 interval 为文本与边框的间距，frame 为 0 时不绘制边框。
 *
 *               【注意】
 *               仅支持 ASCII 可见字符，且所有绘制均受窗口裁剪限制。
 */
#include "Font.h"
#include "UI_Text_Box.h"

#include <stddef.h>
#include <string.h>

#include "UI_Graphic.h"

/**
 * @brief 在指定窗口区域内绘制单个字符
 *
 * @param x             字符绘制的起始X坐标
 * @param y             字符绘制的起始Y坐标
 * @param window_startx 裁剪窗口左上角X坐标
 * @param window_starty 裁剪窗口左上角Y坐标
 * @param window_endx   裁剪窗口右下角X坐标
 * @param window_endy   裁剪窗口右下角Y坐标
 * @param ch            要绘制的字符
 * @param font          字体指针
 * @param inverse       是否反色显示 (0: 正常, 1: 反色)
 */
void UI_DrawChar(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, char ch, const Font_Type *font, uint8_t inverse) {
    // 检查字体指针有效性
    if (font == NULL) {
        return;
    }
    // 检查起始坐标是否超出裁剪窗口范围
    if (x > window_endx || y > window_endy) {
        return;
    }

    // 获取字符点阵数据地址
    uint8_t *Char_Adress = Font_GetAdress(ch, font);
    // 调用底层位图绘制函数
    UI_DrawBitmap(x, y, window_startx, window_starty, window_endx, window_endy, Char_Adress, font->size.size, font->size.width, font->size.height, inverse);
}

/**
 * @brief 在指定窗口区域内绘制字符串
 *
 * @param x             字符串绘制的起始X坐标
 * @param y             字符串绘制的起始Y坐标
 * @param window_startx 裁剪窗口左上角X坐标
 * @param window_starty 裁剪窗口左上角Y坐标
 * @param window_endx   裁剪窗口右下角X坐标
 * @param window_endy   裁剪窗口右下角Y坐标
 * @param str           要绘制的字符串指针
 * @param font          字体指针
 * @param inverse       是否反色显示 (0: 正常, 1: 反色)
 */
void UI_DrawString(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, const uint8_t* str, const Font_Type *font, uint8_t inverse) {
    // 检查字符串和字体指针有效性
    if (str == NULL || font == NULL) {
        return;
    }
    // 检查起始坐标是否超出裁剪窗口范围
    if (x > window_endx || y > window_endy) {
        return;
    }

    // 遍历字符串中的每个字符并绘制
    for (uint8_t index = 0; str[index] != '\0'; index++) {
        // 计算当前字符的X坐标，并绘制
        UI_DrawChar(x + index * font->size.width, y, window_startx, window_starty, window_endx, window_endy, str[index], font, inverse);
    }
}

/**
 * @brief 绘制文本框（包含可选边框和文本内容）
 *
 * @param x             文本框左上角X坐标
 * @param y             文本框左上角Y坐标
 * @param window_startx 裁剪窗口左上角X坐标
 * @param window_starty 裁剪窗口左上角Y坐标
 * @param window_endx   裁剪窗口右下角X坐标
 * @param window_endy   裁剪窗口右下角Y坐标
 * @param text_box      文本框结构体指针
 */
void UI_DrawTextBox(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, UI_Text_Box_Type* text_box) {
    // 检查文本框结构体指针有效性
    if (text_box == NULL) {
        return;
    }
    // 检查起始坐标是否超出裁剪窗口范围
    if (x > window_endx || y > window_endy) {
        return;
    }

    // 如果启用了边框，则绘制矩形框
    if (text_box->frame) {
        // 计算文本框宽度：文本长度 * 字符宽度 + 左右内边距(2 + 2*interval)
        // 计算文本框高度：字符高度 + 上下内边距(2 + 2*interval)
        UI_DrawRect(x, y, window_startx, window_starty, window_endx, window_endy, strlen((const char*)text_box->text) * text_box->font->size.width + 2 + 2 * text_box->interval, text_box->font->size.height + 2 + 2 * text_box->interval, 1);
    }

    // 绘制文本内容，考虑内边距偏移
    UI_DrawString(x + 1 + text_box->interval, y + 1 + text_box->interval, window_startx, window_starty, window_endx, window_endy, text_box->text, text_box->font, text_box->inverse);
}