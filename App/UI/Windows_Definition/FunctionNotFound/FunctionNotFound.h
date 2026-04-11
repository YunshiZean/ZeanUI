#ifndef __FUNCTIONNOTFOUND_H
#define __FUNCTIONNOTFOUND_H
#include <stdint.h>


extern Window_Type Window_FuncNotFound;

void FunctionNotFound_body(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy);
void Window_FuncNotFound_Init();

#endif