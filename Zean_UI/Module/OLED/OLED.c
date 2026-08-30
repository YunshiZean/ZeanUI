/**
 * @file      : OLED.c
 * @brief     : OLED 模块驱动实现（影子显存层）
 * @author    : Zean
 * @date      : 2026/08/30
 * @version   : 2.0
 * @note      :
 *              本文件在设备层之上维护一块影子显存，把"按页写入"的屏幕包装成"按像素读写"。
 *
 *              【内存占用】
 *              GRAM_Buffer 静态占用 128 * 64 / 8 = 1024 字节 RAM，
 *              更换屏幕分辨率时需同步修改 OLED_MAX_X / OLED_MAX_Y / GRAM_SIZE。
 *
 *              【坐标换算】
 *              SSD1306 每字节纵向覆盖 8 行，故 (x, y) 对应
 *              页 = y / 8、位偏移 = y % 8、索引 = 页 * 128 + x。
 *
 *              【使用方式】
 *              OLED_DrawPixel / OLED_Clear 只改显存，不产生 SPI 通信；
 *              必须调用 OLED_Update 才会把整屏数据一次性刷到屏幕上。
 *              更高级的图形与控件绘制请使用应用层 UI 模块。
 */

#include "OLED.h"
#include <string.h>
#include "Debug.h"
#include "ssd1306.h"


#define OLED_MAX_X 128 // 屏幕横向分辨率 (像素)
#define OLED_MAX_Y 64  // 屏幕纵向分辨率 (像素)

#define GRAM_SIZE 1024 // 显存大小: 128 * 64 / 8 = 1024 字节
static uint8_t GRAM_Buffer[GRAM_SIZE] = {0}; // OLED显存缓冲区

/**
 * @brief 将Y坐标转换为SSD1306的页地址(Page)
 * @param y Y坐标 (0-63)
 * @return 页地址 (0-7)
 * @note 该函数不进行范围检测
 */
uint8_t __OLED_Convert_Page(uint8_t y) {
    return y / 8;
}

/**
 * @brief 将Y坐标转换为页内的位偏移(Offset)
 * @param y Y坐标 (0-63)
 * @return 位偏移 (0-7)
 * @note 该函数不进行范围检测
 */
uint8_t __OLED_Convert_Offset(uint8_t y) {
    return y % 8;
}

/**
 * @brief 将(x, y)坐标转换为显存缓冲区的索引
 * @param x X坐标 (0-127)
 * @param y Y坐标 (0-63)
 * @return 显存缓冲区索引
 * @note 该函数不进行范围检测
 */
uint16_t __OLED_Convert_Coordinate(uint8_t x, uint8_t y) {
    uint16_t index = 0;
    index = __OLED_Convert_Page(y) * OLED_MAX_X + x;
    return index;
}

/**
 * @brief 获取指定坐标点在显存缓冲区中的数据指针
 * @param x X坐标
 * @param y Y坐标
 * @return 指向该点所在字节的指针
 * @note 该函数不进行范围检测
 */
uint8_t* __OLED_GRAM_Get_DataAddress(uint8_t x, uint8_t y) {
    return &GRAM_Buffer[__OLED_Convert_Coordinate(x, y)];
}

/**
 * @brief 在一个字节数据的指定位写入0或1
 * @param data 指向目标字节的指针
 * @param offset 位偏移 (0-7)
 * @param value 要写入的值 (0或1)
 */
void __OLED_Write_Bit_OneByte(uint8_t *data, uint8_t offset, uint8_t value) {
    offset %= 8; // 限制偏移量在0-7之间
    if (value) {
        *data |= (1 << offset);   // 置位
    } else {
        *data &= ~(1 << offset);  // 清零
    }
}

/**
 * @brief 内部函数：向显存缓冲区的指定坐标写入一个像素点
 * @param x X坐标
 * @param y Y坐标
 * @param value 像素值 (1:亮, 0:灭)
 * @note 包含边界检查
 */
void __OLED_Write_Bit(uint8_t x, uint8_t y, uint8_t value) {
    if (x < OLED_MAX_X && y < OLED_MAX_Y) {
        __OLED_Write_Bit_OneByte(__OLED_GRAM_Get_DataAddress(x, y), __OLED_Convert_Offset(y), value);
    }
}

/**
 * @brief 在OLED屏幕上绘制一个像素点
 * @param x X坐标
 * @param y Y坐标
 * @param value 像素值 (1:亮, 0:灭)
 */
void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t value) {
    __OLED_Write_Bit(x, y, value);
}

/**
 * @brief 清空OLED显存缓冲区
 * @note 调用后需执行 OLED_Update() 才能生效
 */
void OLED_Clear() {
    memset(GRAM_Buffer, 0, GRAM_SIZE);
}

/**
 * @brief 将显存缓冲区数据刷新到OLED屏幕
 */
void OLED_Update() {
    ssd1306_set_position(0, 0);
    ssd1306_write_data(GRAM_Buffer, GRAM_SIZE);
}

/**
 * @brief 初始化OLED模块
 */
void OLED_Init() {
    ssd1306_init();
    Debug_Printf("OLED Init Complete!");
}



