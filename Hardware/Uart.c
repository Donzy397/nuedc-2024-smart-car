#include "stdio.h"
#include "Uart.h"
#include "oled.h"

/*
	****Veison:2
	****Include:涉及一个串口零和对JY61P的数据的接受，其为100ms发送一次航偏角信息
*/


// 缓冲区定义
#define Uart0_Recv_Buffer_Length_MAX 256//缓冲区最大容量
uint8_t Uart0_Recv_Buffer[Uart0_Recv_Buffer_Length_MAX] = {}; // 串口接收缓冲区
uint8_t Uart0_Recv_Buffer_Index = 0; //串口接受缓冲区索引

//串口标志位定义
bool Uart0_InorOut_Singal_Flag = 0; //单次进出串口标志位  
bool Uart0_InorOUt_FinaL_Flag = 0;//最终进出串口中断标志位
uint8_t Uart0_Recv_Inturn_Flag = 0; //串口按次接受数据索引 

//最终存储数据数组
uint8_t Uart0_Buffer[10] = {0x00,0x00,0x00,0x00};

//串口数据接口指针
uint8_t* Uart0_Pointer = NULL;

//检验和
uint8_t Total_Uart_Num = 0;


// 串口初始化
void Uart_Init()
{
    // 清除串口中断标志
    NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
    // 使能串口中断
    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
 
}


// 串口发送一个字节
void uart0_send_byte(uint8_t byte)
{
    // 当串口0忙的时候等待，不忙的时候再发送传进来字节
    while (DL_UART_isBusy(UART_0_INST) == true);
    // 发送一个字节
    DL_UART_Main_transmitData(UART_0_INST, byte);
}


//JPY61初始化
void Make_Zero_Init()
{
	uart0_send_byte(0xff);
	uart0_send_byte(0xaa);
	uart0_send_byte(0x69);
	uart0_send_byte(0x88);
	uart0_send_byte(0xb5);
	delay_ms(200);
	uart0_send_byte(0xff);
	uart0_send_byte(0xaa);
	uart0_send_byte(0x01);
	uart0_send_byte(0x04);
	uart0_send_byte(0x00);
	delay_ms(3000);
	uart0_send_byte(0xff);
	uart0_send_byte(0xaa);
	uart0_send_byte(0x00);
	uart0_send_byte(0x00);
	uart0_send_byte(0x00);
	
}


// 串口的中断服务函数
void UART_0_INST_IRQHandler(void)
{
    // 如果产生了串口中断
    switch (DL_UART_getPendingInterrupt(UART_0_INST))
    {
        case DL_UART_IIDX_RX: // 如果是接收中断
            
			//拉高标志位
			Uart0_InorOut_Singal_Flag = 1;
			
		
			//数据帧帧头判断
			if(Uart0_Recv_Inturn_Flag == 0 && Uart0_InorOut_Singal_Flag == 1 &&  DL_UART_Main_receiveData(UART_0_INST) == 0x55)
			{
				Total_Uart_Num = Total_Uart_Num + 0x55;
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			
			if(Uart0_Recv_Inturn_Flag == 1 && Uart0_InorOut_Singal_Flag == 1 &&  DL_UART_Main_receiveData(UART_0_INST) == 0x53)
			{
				Total_Uart_Num = Total_Uart_Num + 0x53;
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
		
			
			if(Uart0_Recv_Inturn_Flag == 2 && Uart0_InorOut_Singal_Flag == 1)
			{
				Total_Uart_Num = Total_Uart_Num + DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			if(Uart0_Recv_Inturn_Flag == 3 && Uart0_InorOut_Singal_Flag == 1)
			{
				Total_Uart_Num = Total_Uart_Num + DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			if(Uart0_Recv_Inturn_Flag == 4 && Uart0_InorOut_Singal_Flag == 1)
			{
				Total_Uart_Num = Total_Uart_Num + DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			if(Uart0_Recv_Inturn_Flag == 5 && Uart0_InorOut_Singal_Flag == 1)
			{
				Total_Uart_Num = Total_Uart_Num + DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			//接受数据
			if(Uart0_Recv_Inturn_Flag == 6 && Uart0_InorOut_Singal_Flag == 1)
			{
				Total_Uart_Num = Total_Uart_Num + DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Buffer[Uart0_Recv_Buffer_Index] = DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Buffer_Index++;
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			
			if(Uart0_Recv_Inturn_Flag == 7 && Uart0_InorOut_Singal_Flag == 1)
			{
				Total_Uart_Num = Total_Uart_Num + DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Buffer[Uart0_Recv_Buffer_Index] = DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Buffer_Index++;
				
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			if(Uart0_Recv_Inturn_Flag == 8 && Uart0_InorOut_Singal_Flag == 1)
			{
				Total_Uart_Num = Total_Uart_Num + DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			if(Uart0_Recv_Inturn_Flag == 9 && Uart0_InorOut_Singal_Flag == 1)
			{
				Total_Uart_Num = Total_Uart_Num + DL_UART_Main_receiveData(UART_0_INST);
				Uart0_Recv_Inturn_Flag++;
				Uart0_InorOut_Singal_Flag = 0;
			}
			
			if(Uart0_Recv_Inturn_Flag == 10 && Uart0_InorOut_Singal_Flag == 1)
			{
				if(Total_Uart_Num == DL_UART_Main_receiveData(UART_0_INST))
				{
					//拉低标志位
					Uart0_Recv_Inturn_Flag = 0;
					Uart0_InorOut_Singal_Flag = 0;
					//全部接收完后拉高最终接受标志位
					Uart0_InorOUt_FinaL_Flag = 1;
					Total_Uart_Num = 0;
					Uart0_Recv_Buffer_Index = 0;
				}
				
			}
            if (Uart0_Recv_Buffer_Index == Uart0_Recv_Buffer_Length_MAX-1)
                Uart0_Recv_Buffer_Index = 0;
            break;
        default: // 其他的串口中断
            break;
    }
}




// 处理数据
void Uart_Proc()
{
	//接口指针赋值
	Uart0_Pointer = Uart0_Buffer;
	
	if(Uart0_InorOUt_FinaL_Flag == 1)
	{
		Uart0_InorOUt_FinaL_Flag = 0;
		
		
		//取出缓冲区中数据
		for(int i = 0;i<10;i++)
			Uart0_Buffer[i] = 0;

		for(int i = 0;i<10;i++)
			Uart0_Buffer[i] = Uart0_Recv_Buffer[i];
		
//		OLED_ShowString(0,0,(uint8_t*)"Uart1:",16,1);
//		OLED_ShowString(0,16,(uint8_t*)"Uart2:",16,1);
//		OLED_ShowNum(48,0,Uart0_Buffer[0],5,16,1);
//		OLED_ShowNum(48,16,Uart0_Buffer[1],5,16,1);
	}
}



//串口数据指针接口
uint8_t* Uart0_Inertface_Pointer()
{
	return Uart0_Pointer;
}


//printf只是重定义了字符发送
// printf 函数重定义
int fputc(int ch, FILE *stream)
{
    // 当串口0忙的时候等待，不忙的时候再发送传进来的字符
    while (DL_UART_isBusy(UART_0_INST) == true);
    
    DL_UART_Main_transmitData(UART_0_INST, ch);
    
    return ch;
}

#if !defined(__MICROLIB)
// 不使用微库的话就需要添加下面的函数
#if (__ARMCLIB_VERSION <= 6000000)
// 如果编译器是 AC5 就定义下面这个结构体
struct __FILE
{
    int handle;
};
#endif

FILE __stdout;

// 定义 _sys_exit() 以避免使用半主机模式
void _sys_exit(int x)
{
    x = x;
}
#endif
