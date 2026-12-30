#include "board.h"//主板库文件(大部分的初始化程序和基于滴答计时器的延时函数)
#include "stdio.h"//串口输出printf函数重定向
#include "Uart.h"//定义串口文件
#include "oled.h"//软件IIC显示函数
#include "Geared_Motor.h"//驱动电机头文件



int main(void)
{
	board_init();//主板初始化(包含大部分的初始化)
	NVIC_EnableIRQ(Key_INT_IRQN);//开启按键引脚的GPIOA端口中断
	
	
    while (1) 
    {  	
		
		
		
		
		Count_Num();
		Geared_Motor_Proc();//控制电机
		
		Uart_Proc();//串口数据处理函数
		OLED_Proc();////主要约束了OLED屏幕的刷新次数，减少对资源的展通
    }
	
}


















