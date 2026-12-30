#include "SG90.h"
#include "Uart.h"
#include "oled.h"


void Set_Angle(uint16_t ale)
{
	DL_TimerA_setCaptureCompareValue(PWM_B20_INST,ale,GPIO_PWM_B20_C1_IDX);
	

}


void SG90_Proc()
{
	uint8_t angle = (Uart_Inertface_Pointer())[0];
	uint16_t angle_Num = 0;
	
	OLED_ShowNum(0,48,angle,5,16,1);
	angle_Num = 800-((angle/45.0+1)*20);
	OLED_ShowNum(48,48,angle_Num,5,16,1);
	
	Set_Angle(angle_Num);
}