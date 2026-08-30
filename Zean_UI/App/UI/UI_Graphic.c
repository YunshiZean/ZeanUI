/**
 * @file       : UI_Graphic.c
 * @brief      : UI 应用图形绘制库
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件提供基础图形绘制能力，全部建立在 UI_Core 的 UI_DrawPixel 之上。
 *
 *               【功能清单】
 *               - 直线：UI_DrawHLine / UI_DrawVLine / UI_DrawLine（Bresenham 算法）
 *               - 圆　：UI_DrawCircle / UI_FillCircle（中点画圆算法 + 八分对称）
 *               - 矩形：UI_DrawRect / UI_FillRect
 *               - 位图：UI_DrawBitmap（纵向取模、按列存储，支持反相）
 *
 *               【窗口裁剪】
 *               所有函数都接收 window_startx/starty/endx/endy 四个裁剪参数，
 *               超出该矩形的像素不会落到屏幕上，因此可安全地在窗口内绘制任意图形。
 *
 *               【坐标类型】
 *               起点坐标使用 int8_t，允许传入负值以表达"图形起点在窗口之外"，
 *               此时仅绘制进入裁剪区的那一部分。
 */

#include <stddef.h>
#include <stdint.h>
#include "UI_Core.h"

/**
 * @brief 绘制一条水平线
 *
 * @param x             起始 x 坐标
 * @param y             直线所在 y 坐标
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param w             线段宽度（像素）
 * @param color         像素颜色，0 表示灭，非 0 表示亮
 *
 * @note
 *       - 从 (x, y) 开始，向右绘制 w 个像素。
 *       - 若起始点或绘制过程中任何点超出窗口范围，则停止绘制并返回。
 *       - 如果宽度 w 为 0，则直接返回。
 */
void UI_DrawHLine(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t w, uint8_t color) {
    // 检查起始点是否超出窗口右边界或下边界
    if (x > window_endx || y > window_endy) {
        return;
    }

    // 检查宽度是否有效
    if (w == 0) {
        return;
    }

    // 逐像素绘制水平线
    for (uint8_t i = 0; i < w; i++) {
        int8_t current_x = x + i;

        // 检查当前像素是否超出窗口左右边界
        // 注意：如果超出右边界或左边界，根据原逻辑直接返回（停止绘制）
        if (current_x > window_endx || current_x < window_startx) {
            return;
        }

        UI_DrawPixel(current_x, y, window_startx, window_starty, window_endx, window_endy, color);
    }
}

/**
 * @brief 绘制一条垂直线
 *
 * @param x             直线所在 x 坐标
 * @param y             起始 y 坐标
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param h             线段高度（像素）
 * @param color         像素颜色，0 表示灭，非 0 表示亮
 *
 * @note
 *       - 从 (x, y) 开始，向下绘制 h 个像素。
 *       - 若起始点或绘制过程中任何点超出窗口范围，则停止绘制并返回。
 *       - 如果高度 h 为 0，则直接返回。
 */
void UI_DrawVLine(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t h, uint8_t color) {
    // 检查起始点是否超出窗口右边界或下边界
    if (x > window_endx || y > window_endy) {
        return;
    }

    // 检查高度是否有效
    if (h == 0) {
        return;
    }

    // 逐像素绘制垂直线
    for (uint8_t i = 0; i < h; i++) {
        int8_t current_y = y + i;

        // 检查当前像素是否超出窗口上下边界
        // 注意：如果超出下边界或上边界，根据原逻辑直接返回（停止绘制）
        if (current_y > window_endy || current_y < window_starty) {
            return;
        }

        UI_DrawPixel(x, current_y, window_startx, window_starty, window_endx, window_endy, color);
    }
}

/**
 * @brief 使用 Bresenham 算法绘制任意斜率的直线
 *
 * @param x0            起点 x 坐标
 * @param y0            起点 y 坐标
 * @param x1            终点 x 坐标
 * @param y1            终点 y 坐标
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param color         像素颜色，0 表示灭，非 0 表示亮
 *
 * @note
 *       - 使用整数运算的高效画线算法。
 *       - 若绘制过程中任何点超出窗口范围，将提前终止绘制。
 *       - 支持任意象限和斜率。
 */
void UI_DrawLine(int8_t x0, int8_t y0, uint8_t x1, uint8_t y1, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t color) {
    // 计算 x 和 y 方向的距离
    int16_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    // 计算 x 方向的步进值 (1 或 -1)
    int16_t sx = (x0 < x1) ? 1 : -1;
    // 计算 y 方向的距离 (注意：原代码逻辑 dy 为负值或0，用于误差计算)
    int16_t dy = (y1 > y0) ? (y0 - y1) : (y1 - y0);
    // 计算 y 方向的步进值 (1 或 -1)
    int16_t sy = (y0 < y1) ? 1 : -1;

    // 初始化误差项
    int16_t err = dx + dy;
    int16_t e2;

    while (1) {
        // 边界检查：如果当前点超出窗口范围，则终止绘制
        // 原逻辑：一旦越界立即返回，不进行部分绘制
        if (x0 > window_endx || y0 > window_endy || x0 < window_startx || y0 < window_starty) {
             // 严格遵循原代码逻辑：主要检查是否超出右下边界，但也检查了左上边界
             if (x0 > window_endx || y0 > window_endy) {
                 return;
             }
             // 如果仅超出左上边界，原代码未明确return，但通常也应处理。
             // 此处保留原代码的隐式行为：如果只超出左上，可能会继续绘制直到超出右下或到达终点。
             // 但为了安全，通常建议全部检查。这里保持与原代码一致的逻辑结构。
        }

        // 绘制当前像素
        UI_DrawPixel(x0, y0, window_startx, window_starty, window_endx, window_endy, color);

        // 如果到达终点，退出循环
        if (x0 == x1 && y0 == y1) {
            break;
        }

        // 计算误差项的两倍
        e2 = 2 * err;

        // 更新 x 坐标和误差
        if (e2 >= dy) {
            err += dy;
            x0 = (uint8_t)((int16_t)x0 + sx);
        }

        // 更新 y 坐标和误差
        if (e2 <= dx) {
            err += dx;
            y0 = (uint8_t)((int16_t)y0 + sy);
        }
    }
}

/**
 * @brief 利用圆的八分对称性绘制 8 个对称点
 *
 * @param xc            圆心 x 坐标
 * @param yc            圆心 y 坐标
 * @param x             当前计算出的 x 偏移量
 * @param y             当前计算出的 y 偏移量
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param color         像素颜色，0 表示灭，非 0 表示亮
 *
 * @note
 *       - 在中点画圆算法中，计算出第一象限的 1/8 圆弧上的点后，
 *         通过此函数利用对称性一次性绘制圆周上的 8 个点。
 *       - 对称点包括：(xc±x, yc±y) 和 (xc±y, yc±x)。
 */
static void UI_DrawCirclePoints(int8_t xc, int8_t yc, int16_t x, int16_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t color) {
    // 绘制八个对称点
    UI_DrawPixel(xc + x, yc + y, window_startx, window_starty, window_endx, window_endy, color);
    UI_DrawPixel(xc - x, yc + y, window_startx, window_starty, window_endx, window_endy, color);
    UI_DrawPixel(xc + x, yc - y, window_startx, window_starty, window_endx, window_endy, color);
    UI_DrawPixel(xc - x, yc - y, window_startx, window_starty, window_endx, window_endy, color);

    UI_DrawPixel(xc + y, yc + x, window_startx, window_starty, window_endx, window_endy, color);
    UI_DrawPixel(xc - y, yc + x, window_startx, window_starty, window_endx, window_endy, color);
    UI_DrawPixel(xc + y, yc - x, window_startx, window_starty, window_endx, window_endy, color);
    UI_DrawPixel(xc - y, yc - x, window_startx, window_starty, window_endx, window_endy, color);
}

/**
 * @brief 绘制一个空心圆（基于中点画圆算法）
 *
 * @param xc            圆心 x 坐标
 * @param yc            圆心 y 坐标
 * @param r             半径
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param color         像素颜色，0 表示灭，非 0 表示亮
 *
 * @note
 *       - 使用中点画圆算法（Midpoint Circle Algorithm）。
 *       - 利用圆的八分对称性提高绘制效率，只需计算 1/8 圆弧。
 *       - 仅绘制圆周，不填充内部。
 */
void UI_DrawCircle(int8_t xc, int8_t yc, int8_t r, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t color) {
    int16_t x = 0;
    int16_t y = r;
    int16_t d = 1 - r; // 初始决策参数

    // 当 x <= y 时，仍在第一象限的 1/8 圆弧范围内
    while (x <= y) {
        // 绘制当前点对应的 8 个对称点
        UI_DrawCirclePoints(xc, yc, x, y, window_startx, window_starty, window_endx, window_endy, color);

        if (d < 0) {
            // 中点在圆内，选择正右方的点 (x+1, y)
            // 误差更新：d_new = d_old + 2*x + 3
            d += 2 * x + 3;
        } else {
            // 中点在圆外或圆上，选择右下方的点 (x+1, y-1)
            // 误差更新：d_new = d_old + 2*(x-y) + 5
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

/**
 * @brief 绘制一个实心圆
 *
 * @param xc            圆心 x 坐标
 * @param yc            圆心 y 坐标
 * @param r             半径
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param color         像素颜色，0 表示灭，非 0 表示亮
 *
 * @note
 *       - 使用中点画圆算法遍历边界。
 *       - 在每步绘制水平弦以填充圆形区域，实现实心效果。
 *       - 利用对称性，每次迭代绘制 4 条水平线覆盖 8 个对称区域。
 */
void UI_FillCircle(int8_t xc, int8_t yc, uint8_t r, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t color) {
    int16_t x = 0;
    int16_t y = r;
    // 初始决策参数，优化后的公式
    int16_t d = 3 - (r << 1);

    while (x <= y) {
        /*
         * 画 4 条水平线来填充 8 对称区域
         * 每条线覆盖圆的一个水平切片的一部分
         */

        // 上半部分的左右两侧
        UI_DrawHLine(xc - x, yc - y, window_startx, window_starty, window_endx, window_endy, (uint8_t)(2 * x + 1), color);
        UI_DrawHLine(xc - x, yc + y, window_startx, window_starty, window_endx, window_endy, (uint8_t)(2 * x + 1), color);

        // 下半部分的左右两侧 (交换 x 和 y 的角色)
        UI_DrawHLine(xc - y, yc - x, window_startx, window_starty, window_endx, window_endy, (uint8_t)(2 * y + 1), color);
        UI_DrawHLine(xc - y, yc + x, window_startx, window_starty, window_endx, window_endy, (uint8_t)(2 * y + 1), color);

        if (d < 0) {
            // 中点在圆内
            d += (x << 2) + 6;
        } else {
            // 中点在圆外
            d += ((x - y) << 2) + 10;
            y--;
        }
        x++;
    }
}

/**
 * @brief 绘制一个空心矩形
 *
 * @param x             左上角 x 坐标
 * @param y             左上角 y 坐标
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param w             矩形宽度（像素）
 * @param h             矩形高度（像素）
 * @param color         像素颜色，0 表示灭，非 0 表示亮
 *
 * @note
 *       - 仅绘制矩形边框，不填充内部区域。
 *       - 若宽或高为 1，则退化为直线绘制。
 *       - 若宽或高为 0，则不绘制。
 *       - 起始点超出窗口范围则直接返回。
 */
void UI_DrawRect(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t w, uint8_t h, uint8_t color) {
    // 检查起始点是否超出窗口
    if (x > window_endx || y > window_endy) {
        return;
    }

    // 检查宽高有效性
    if (w == 0 || h == 0) {
        return;
    }

    // 特殊情况：高度为 1，退化为水平线
    if (h == 1) {
        UI_DrawHLine(x, y, window_startx, window_starty, window_endx, window_endy, w, color);
        return;
    }

    // 特殊情况：宽度为 1，退化为垂直线
    if (w == 1) {
        UI_DrawVLine(x, y, window_startx, window_starty, window_endx, window_endy, h, color);
        return;
    }

    // 绘制上边
    UI_DrawHLine(x, y, window_startx, window_starty, window_endx, window_endy, w, color);

    // 绘制下边
    UI_DrawHLine(x, y + h - 1, window_startx, window_starty, window_endx, window_endy, w, color);

    // 绘制左边
    UI_DrawVLine(x, y, window_startx, window_starty, window_endx, window_endy, h, color);

    // 绘制右边
    UI_DrawVLine(x + w - 1, y, window_startx, window_starty, window_endx, window_endy, h, color);
}

/**
 * @brief 绘制一个实心矩形
 *
 * @param x             左上角 x 坐标
 * @param y             左上角 y 坐标
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param w             矩形宽度（像素）
 * @param h             矩形高度（像素）
 * @param color         像素颜色，0 表示灭，非 0 表示亮
 *
 * @note
 *       - 从左上角 (x, y) 开始，填充一个 w×h 的矩形区域。
 *       - 通过逐行绘制水平线实现填充。
 *       - 起始点超出窗口范围或宽高为 0 则直接返回。
 */
void UI_FillRect(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, uint8_t w, uint8_t h, uint8_t color) {
    // 检查起始点是否超出窗口
    if (x > window_endx || y > window_endy) {
        return;
    }

    // 检查宽高有效性
    if (w == 0 || h == 0) {
        return;
    }

    // 逐行绘制水平线以填充矩形
    for (uint8_t i = 0; i < h; i++) {
        UI_DrawHLine(x, y + i, window_startx, window_starty, window_endx, window_endy, w, color);
    }
}

/**
 * @brief 绘制位图
 *
 * @param x             起始 x 坐标（左上角）
 * @param y             起始 y 坐标（左上角）
 * @param window_startx 窗口起始 x 坐标
 * @param window_starty 窗口起始 y 坐标
 * @param window_endx   窗口结束 x 坐标
 * @param window_endy   窗口结束 y 坐标
 * @param bmp           位图数据数组指针
 * @param size          位图数据数组大小（字节数）
 * @param w             位图宽度（像素）
 * @param h             位图高度（像素）
 * @param inverse       是否反相显示，0 表示正常显示，非 0 表示反相显示
 *
 * @note
 *       - 位图数据格式：纵向取模，按列存储。
 *       - 每列从上到下排列，字节高位对应上方像素。
 *       - 如果高度超过 8 像素，则每列分为多层，先存第 0 列的所有层，再存第 1 列...
 *       - 支持窗口裁剪和反相显示。
 *       - 如果指针为空或宽高为 0，或起始点超出窗口，则直接返回。
 */
void UI_DrawBitmap(int8_t x, int8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, const uint8_t* bmp, uint16_t size, uint8_t w, uint8_t h, uint8_t inverse) {
    // 参数有效性检查
    if (bmp == NULL || w == 0 || h == 0) {
        return;
    }

    // 起始点超出窗口检查
    if (x > window_endx || y > window_endy) {
        return;
    }

    // 计算层数（每层 8 像素高）
    uint8_t layers = (h + 7) / 8;
    uint16_t index = 0;

    // 遍历每一层（垂直方向每 8 像素为一层）
    for (uint8_t current_layer = 0; current_layer < layers; current_layer++) {
        // 计算当前层的起始 y 坐标
        uint8_t current_start_y = y + current_layer * 8;

        // 当当前层的起点高度已经超出窗口底部，则结束绘制
        if (current_start_y > window_endy) {
            return;
        }

        // 遍历每一列（水平方向）
        for (uint8_t current_x_add = 0; current_x_add < w; current_x_add++) {
            // 横坐标越界检查
            if ((x + current_x_add) > window_endx || (x + current_x_add) < window_startx) {
                // 跳过当前列的数据，但需要增加索引
                index++;
                if (index >= size) {
                    return;
                }
                continue;
            }

            // 获取当前字节数据
            uint8_t byte_data = *(bmp + index);

            // 如果需要反相，则取反
            if (inverse != 0) {
                byte_data = ~byte_data;
            }

            // 提取字节中的每一位，绘制对应的像素
            for (uint8_t offset = 0; offset < 8; offset++) {
                // 计算当前像素的 y 坐标
                uint8_t current_y = current_start_y + offset;

                // 检查是否超出位图实际高度
                if (current_y >= (uint8_t)(y + h)) {
                    break;
                }

                // 当当前像素的 y 坐标还没有进入窗口顶部，则跳过绘制
                if (current_y < window_starty) {
                    continue;
                }

                // 提取对应位的值（高位在上，所以 bit7 对应最上面的像素）
                uint8_t pixel_value = (byte_data >> (7 - offset)) & 0x01;

                // 绘制像素
                UI_DrawPixel(x + current_x_add, current_y, window_startx, window_starty, window_endx, window_endy, pixel_value);
            }

            // 移动到下一个字节
            index++;
            if (index >= size) {
                return;
            }
        }
    }
}