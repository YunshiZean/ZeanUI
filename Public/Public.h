#ifndef __PUBLIC_H
#define __PUBLIC_H
#include<stdbool.h>
#include <stdint.h>


/*****************************************
 * 此处用于声明全局变量，请勿删除
 *****************************************/
extern char uart1_rx_data[10]; //uart1串口接收缓存
extern bool uart1_rx_flag; //uart1串口接收标志
extern bool uart1_tx_flag;
extern uint16_t FPS; //帧率
#endif


