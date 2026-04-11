#ifndef __KEY_H__
#define __KEY_H__

#include <stdbool.h>
#include "main.h"


#define conf_key_read(port,pin) HAL_GPIO_ReadPin(port,pin)
#define conf_key_delay(ms) HAL_Delay(ms)

bool key_read(GPIO_TypeDef* key_port, uint16_t key_pin);




#endif