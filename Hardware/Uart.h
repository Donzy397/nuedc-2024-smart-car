#ifndef _UART_H_
#define _UART_H_

#include "board.h"

void Uart_Init();
void Make_Zero_Init();//∂‘JY61P≥ı ºªØ

void uart0_send_byte(uint8_t byte);
void Uart_Proc();

uint8_t* Uart0_Inertface_Pointer();

#endif
