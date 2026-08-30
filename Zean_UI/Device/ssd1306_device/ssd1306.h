/**
 * @file       : ssd1306.h
 * @brief      : SSD1306 OLED 驱动接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件声明 SSD1306 的底层控制接口，仅面向模块层调用。
 *
 *               【接口分类】
 *               通信  : ssd1306_write_cmd / ssd1306_write_data
 *               显示  : ssd1306_display_on / off
 *               电源  : ssd1306_charge_pump_on / off、ssd1306_sleep_mod_on / off
 *               寻址  : ssd1306_set_seg / set_page / set_position
 *               流程  : ssd1306_init / ssd1306_reset / ssd1306_clear
 *
 *               仅支持 128x64 分辨率的 SPI 接口屏幕，
 *               移植所需适配的四个底层函数见 ssd1306.c 文件头。
 */
#ifndef __SSD1306_H
#define __SSD1306_H

#include <stdint.h>


void ssd1306_write_cmd(uint8_t cmd);
void ssd1306_write_data(uint8_t* data, uint16_t size);

void ssd1306_display_on();
void ssd1306_display_off();
void ssd1306_charge_pump_on();
void ssd1306_charge_pump_off();
void ssd1306_set_seg(uint8_t seg);
void ssd1306_set_page(uint8_t page);
void ssd1306_set_position(uint8_t page, uint8_t seg);
void ssd1306_sleep_mod_on();
void ssd1306_sleep_mod_off();

void ssd1306_reset(void);
void ssd1306_clear(void);
void ssd1306_init(void);

#endif