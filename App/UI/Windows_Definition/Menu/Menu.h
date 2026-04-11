#ifndef __MENU_H
#define __MENU_H
#include "UI_Window.h"

extern Window_Type Window_MainMenu;
void Window_MainMenu_body(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy);
void Window_MainMenu_Init();

extern Window_Type Window_GameMenu;;
void Window_GameMenu_body(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy);
void Window_GameMenu_Init();
#endif