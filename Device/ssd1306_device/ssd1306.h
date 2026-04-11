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