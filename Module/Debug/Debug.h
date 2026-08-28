#ifndef __DEBUG_H
#define __DEBUG_H
#include "main.h"
#include <stdbool.h>
#include <stdint.h>

void Debug_Init();
HAL_StatusTypeDef Debug_Printf(const char *format, ...);
bool Debug_Input_Check();
bool Debug_Get_Message(char* buffer, uint16_t len);
#endif
