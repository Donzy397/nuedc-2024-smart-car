#include "board.h"
#include "Geared_Motor.h"
#include "oled.h"
#include "stdio.h"
#include "Uart.h"



#define Speed_1_1 30
#define Speed_2_1 26
#define Speed_3_1 22
#define Speed_4_1 16
#define Speed_5_1 10
#define Zero_Speed_1 0


static uint8_t Count_NUm_1 = 0;



//接受串口数据指针
uint8_t* Uart_Pointer = NULL;
//接受航偏角
float YAW = 0;
//航偏角输出PWM
float YAW_Pianxaing_pwm = 0;//航偏角对应输出调节PWM

int Qdflag=0;
float Now_target=0;
int Bias = 0;

//速度环PI结构体
typedef struct Vel_PI{
	float KP;
	float KI;
}Vel_PI;
//直线行驶速度环PI实例化参数
Vel_PI Left_Motor_PI_Stright = {0.2,0.45};//直线PI
Vel_PI Right_Motor_PI_Stright = {0.2,0.5};//直线PI


Vel_PI Left_Motor_PI_Wan = {0.4,0.75};//循迹PI
Vel_PI Right_Motor_PI_Wan = {0.4,0.75};//循迹PI


Vel_PI Left_Motor_PI = {0,0};//函数中PI
Vel_PI Right_Motor_PI = {0,0};//函数中PI




//角度环PD结构体
typedef struct Angal_PD{
	float KP;
	float KD;
}Angal_PD;
//直线行驶角度环PD实例化参数
Angal_PD Turn_Ways_PD = {0.5,0.6};//直线PD
//使能角度环标志位
bool Enable_Angal_Loop_FLag = 1;




volatile float Encoder_From_Motor_L = 0;//来自右电机的编码值
volatile uint16_t Encoder_To_PI_L= 0;//编码计数
static uint16_t Motor_Pwm_From_PI_L = 200;////经过PI计算输出到右电机的PWM值
static float Target_Encoder_Value_L = 30;//单位时间目标编码值
static uint16_t Speed_L;//转换单位时间目标编码值



volatile float Encoder_From_Motor_R = 0;//来自右电机的编码值
volatile uint16_t Encoder_To_PI_R= 0;//编码计数
static uint16_t Motor_Pwm_From_PI_R = 200;////经过PI计算输出到右电机的PWM值
static float Target_Encoder_Value_R = 30;//单位时间目标编码值
static uint16_t Speed_R = 0;//转换单位时间目标编码值








//电机初始化
void Geared_Motor_Init()
{	
	//设置电机初始方向
	DL_GPIO_setPins(Motor_Left_PORT,Motor_Left_PIN_23_PIN);//B向
	DL_GPIO_clearPins(Motor_Left_PORT,Motor_Left_PIN_24_PIN);//A向
	
	DL_GPIO_setPins(Motor_Right_PORT,Motor_Right_PIN_21_PIN);//B向
	DL_GPIO_clearPins(Motor_Right_PORT,Motor_Right_PIN_22_PIN);//A向
	
	DL_TimerA_setCaptureCompareValue(PWM_A25_INST,199,GPIO_PWM_A25_C1_IDX);
	DL_TimerA_setCaptureCompareValue(PWM_B9_INST,199,GPIO_PWM_B9_C1_IDX);
	
	NVIC_EnableIRQ(Encoder_INT_IIDX);//使能编码端口
	
}



//左轮速度增量式PI
uint16_t Incremental_PI_L(uint16_t Encoder, uint16_t Target)   
{ 	
	
	static float Bias_L = 0;
	static float Pwm_L = 0;
	static float Last_bias_L = 0;
	
	Bias_L=(float)Encoder-(float)Target; 	                   //计算偏差
	Pwm_L += Left_Motor_PI.KI*(Bias_L-Last_bias_L)+Left_Motor_PI.KP*Bias_L;   //增量式PI控制器
	Last_bias_L=Bias_L;	                                    	//保存上一次偏差 
	
	if (Pwm_L > 200.0f) Pwm_L = 199.0f; // 假设PWM上限是200 
    if (Pwm_L < 0.0f) Pwm_L = 199.0f; // 假设PWM下限是0  
	return Pwm_L;
}




//右轮速度增量式PI
uint16_t Incremental_PI_R(uint16_t Encoder, uint16_t Target)   
{ 	
	static float Bias_R = 0;
	static float Pwm_R = 0;
	static float Last_bias_R = 0;
	
	Bias_R=(float)Encoder-(float)Target;                      //计算偏差
	Pwm_R += Right_Motor_PI.KI*(Bias_R-Last_bias_R)+Right_Motor_PI.KP*Bias_R;   //增量式PI控制器
	Last_bias_R=Bias_R;	                                    	//保存上一次偏差 
	
	
	if (Pwm_R > 200.0f) Pwm_R = 199.0f; // 假设PWM上限是200
    if (Pwm_R < 0.0f) Pwm_R = 199.0f; // 假设PWM下限是0  
	return Pwm_R;                   //增量输出
}

// 辅助函数：将角度保持在-180到180度范围内
int normalize_angle_180(int angle)
{
    while (angle > 180) {
        angle -= 360;
    }
    while (angle < -180) {
        angle += 360;
    }
    return angle;
}


// 航偏角计算PD控制函数
int Turn_ways(int yaw,int Target_Yaw)
{
    static int turn_pwm = 0;
    static int bias = 0;
    static int last_bias = 0;
    int Turn_Target = 1; // 假设目标为1

	    // 将当前角度和目标角度规范化到-180到180度范围
    yaw = normalize_angle_180(yaw);
    Target_Yaw = normalize_angle_180(Target_Yaw);

    // 计算偏差，确保偏差在-180度到180度之间
    bias = yaw - Target_Yaw;
    bias = normalize_angle_180(bias); // 再次规范化偏差，确保在-180到180度范围内
    //OLED_ShowNum(48,32,bias,5,16,1);
//	if(bias>200)
//		bias=360-bias;
//	if(bias<-200)
//		bias=360+bias;
//		

    // PD控制计算
    turn_pwm = Turn_Target * (Turn_Ways_PD.KP * bias + Turn_Ways_PD.KD * (bias - last_bias));

    // 对PWM输出进行限制
    if (turn_pwm > 20) {
        turn_pwm = 20;
    }
    if (turn_pwm < -20) { // 允许负方向的PWM
        turn_pwm = -20;
    }

    // 更新上一次偏差
    last_bias = bias;
    Bias=bias;
    return turn_pwm;
}






//中断读取编码值
//PA12外部中断函数
void GROUP1_IRQHandler(void)//Group1的中断服务函数
{
	uint32_t Encoder_L = DL_GPIO_getEnabledInterruptStatus(Encoder_PORT,Encoder_L_A_PIN); 
	uint32_t Encoder_R = DL_GPIO_getEnabledInterruptStatus(Encoder_PORT,Encoder_R_A_PIN); 
	
	if((Encoder_L & Encoder_L_A_PIN) != 0)
	{
		Encoder_From_Motor_L++;
		DL_GPIO_clearInterruptStatus(Encoder_PORT,Encoder_L_A_PIN);//
	}
	
	
	if((Encoder_R & Encoder_R_A_PIN) != 0)
	{
		Encoder_From_Motor_R++;
		DL_GPIO_clearInterruptStatus(Encoder_PORT,Encoder_R_A_PIN);//
	}
}



//定时器的中断服务函数 已配置为100ms的周期
void TIMER_0_INST_IRQHandler(void)
{ 
	//如果产生了定时器中断
    switch( DL_TimerG_getPendingInterrupt(TIMER_0_INST) )
    {
        case DL_TIMER_IIDX_ZERO://如果是0溢出中断
			Encoder_To_PI_L = Encoder_From_Motor_L;
			Encoder_From_Motor_L = 0;
		
			Encoder_To_PI_R = Encoder_From_Motor_R;
			Encoder_From_Motor_R = 0;
			
		
		static int i = 0;
		i++;
		if(i == 5)
		{
			i = 0;
			//DL_GPIO_togglePins(Led_PORT,Led_PIN_7_PIN);
			
		
			DL_GPIO_clearPins(Led_PORT,Led_PIN_7_PIN);
			DL_GPIO_setPins(WulaWula_PORT,WulaWula_PIN_2_PIN);
		}
	
        default://其他的定时器中断
            break;
    }
}







//减速电机处理函数
void Geared_Motor_Proc_1()
{
	Right_Motor_PI = Right_Motor_PI_Stright;
		Left_Motor_PI = Left_Motor_PI_Stright;
	
	
	//八路循迹
	bool R4 = DL_GPIO_readPins(Grey_Sensor_PIN_12_PORT,Grey_Sensor_PIN_12_PIN);
	bool R3 = DL_GPIO_readPins(Grey_Sensor_PIN_13_PORT,Grey_Sensor_PIN_13_PIN);
	bool R2 = DL_GPIO_readPins(Grey_Sensor_PIN_14_PORT,Grey_Sensor_PIN_14_PIN);
	bool R1 = DL_GPIO_readPins(Grey_Sensor_PIN_15_PORT,Grey_Sensor_PIN_15_PIN);
	bool L1 = DL_GPIO_readPins(Grey_Sensor_PIN_16_PORT,Grey_Sensor_PIN_16_PIN);
	bool L2 = DL_GPIO_readPins(Grey_Sensor_PIN_17_PORT,Grey_Sensor_PIN_17_PIN);
	bool L3 = DL_GPIO_readPins(Grey_Sensor_PIN_18_PORT,Grey_Sensor_PIN_18_PIN);
	bool L4 = DL_GPIO_readPins(Grey_Sensor_PIN_8_PORT,Grey_Sensor_PIN_8_PIN);

	//从左往右PIN_8~PIN_12
	//低电平:L1,R1 返回速度:L:Speed_1 R:Speed_1 
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 == 0 && R1 == 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_1;
	}
	
	
	//全白原速行驶函数
	//低电平:无
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_1;
	}
	
	//低电平:L1
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 == 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_2;
		Target_Encoder_Value_R = Speed_1;
	}
	//低电平:L1,2
	if(L4 > 0 && L3 > 0 && L2 == 0 && L1 == 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_2;
		Target_Encoder_Value_R = Speed_1;
	}
	//低电平:L2
	if(L4 > 0 && L3 > 0 && L2 == 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_3;
		Target_Encoder_Value_R = Speed_1;
	}
	//低电平:L2,3
	if(L4 > 0 && L3 == 0 && L2 == 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_3;
		Target_Encoder_Value_R = Speed_1;
	}
	//低电平:L3
	if(L4 > 0 && L3 == 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_4;
		Target_Encoder_Value_R = Speed_1;
	}
	//低电平:L3,4
	if(L4 == 0 && L3 == 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_4;
		Target_Encoder_Value_R = Speed_1;
	}
	//低电平:L4
	if(L4 == 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_5;
		Target_Encoder_Value_R = Speed_1;
	}
	
	
	//低电平:R1
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 == 0 && R2 > 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_2;
	}
	//低电平:R1,2
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 == 0 && R2 == 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_2;
	}
	//低电平:R2
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 == 0 && R3 > 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_3;
	}
	//低电平:R2,3
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 == 0 && R3 == 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_3;
	}
	//低电平:R3
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 == 0 && R4 > 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_4;
	}
	//低电平:R3,4
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 == 0 && R4 == 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_4;
	}
	//低电平:R4
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 == 0)
	{
		Target_Encoder_Value_L = Speed_1;
		Target_Encoder_Value_R = Speed_5;
	}

	
	//取出串口数组地址
	Uart_Pointer = Uart0_Inertface_Pointer();
	//带符号位16位数值转化为float类型
	YAW = (float)((short)(Uart_Pointer[1]<<8)|Uart_Pointer[0])/32768.0*180;
	
	
	if(Count_NUm%3==1)
	{
		if(Count_NUm==3)
			//delay_ms(500);
		
		
		Right_Motor_PI = Right_Motor_PI_Stright;
		Left_Motor_PI = Left_Motor_PI_Stright;
	}
	if(Count_NUm%2==0)
	{
		Right_Motor_PI = Right_Motor_PI_Wan;
		Left_Motor_PI = Left_Motor_PI_Wan;
	}
	
	//使能偏航角输出PWM程序
	if(Count_NUm % 2 == 1)
	{
		if(Qdflag==10)
		{
//		if(Count_NUm == 3)
			YAW_Pianxaing_pwm = Turn_ways(YAW,Now_target);
//		if(Count_NUm == 1)
//			YAW_Pianxaing_pwm = Turn_ways(YAW,Now_target);
	}
	}
	else
		YAW_Pianxaing_pwm = 0;
	
	if(Qdflag<10)
		Qdflag++;
	Speed_L = (uint8_t)(Target_Encoder_Value_L/255.0*340);//340为满偏
	Speed_R = (uint8_t)(Target_Encoder_Value_R/255.0*340);//340为满偏
	
	//速度转PWM值
	Motor_Pwm_From_PI_L = Incremental_PI_L(Encoder_To_PI_L - YAW_Pianxaing_pwm,Speed_L);
	Motor_Pwm_From_PI_R = Incremental_PI_R(Encoder_To_PI_R + YAW_Pianxaing_pwm,Speed_R);

	//输出PWM波
	DL_TimerA_setCaptureCompareValue(PWM_A25_INST,Motor_Pwm_From_PI_L,GPIO_PWM_A25_C1_IDX);
	DL_TimerA_setCaptureCompareValue(PWM_B9_INST,Motor_Pwm_From_PI_R,GPIO_PWM_B9_C1_IDX);
	
	
	//将float类型的MPU_6050_Pianxaing_pwm先转为正数再输出为数值类型
	if(YAW_Pianxaing_pwm > 0)
		YAW_Pianxaing_pwm = YAW_Pianxaing_pwm;
	else
		YAW_Pianxaing_pwm = -YAW_Pianxaing_pwm;
	
	
	//将float类型的YAW先转为正数再输出为数值类型
	if(YAW > 0)
		YAW = YAW;
	else
		YAW = -YAW;
	
//	Bias = YAW - Now_target;
	
	//OLED显示函数

	OLED_ShowString(0,0,(uint8_t*)"YAW:",16,1);
	OLED_ShowNum(48,0,YAW,5,16,1);
	OLED_ShowNum(0,32,Count_NUm*100,5,16,1);
	OLED_ShowNum(48,32,Bias,5,16,1);
	OLED_ShowNum(0,16,Left_Motor_PI.KP*100,5,16,1);
	OLED_ShowNum(48,16,Left_Motor_PI.KI*100,5,16,1);
	
	OLED_ShowNum(0,48,Encoder_To_PI_L*100,5,16,1);
	
	OLED_ShowNum(48,48,Encoder_To_PI_R*100,5,16,1);
	
	}


void Count_Num_1()
{		
	//八路循迹
	bool R4 = DL_GPIO_readPins(Grey_Sensor_PIN_12_PORT,Grey_Sensor_PIN_12_PIN);
	bool R3 = DL_GPIO_readPins(Grey_Sensor_PIN_13_PORT,Grey_Sensor_PIN_13_PIN);
	bool R2 = DL_GPIO_readPins(Grey_Sensor_PIN_14_PORT,Grey_Sensor_PIN_14_PIN);
	bool R1 = DL_GPIO_readPins(Grey_Sensor_PIN_15_PORT,Grey_Sensor_PIN_15_PIN);
	bool L1 = DL_GPIO_readPins(Grey_Sensor_PIN_16_PORT,Grey_Sensor_PIN_16_PIN);
	bool L2 = DL_GPIO_readPins(Grey_Sensor_PIN_17_PORT,Grey_Sensor_PIN_17_PIN);
	bool L3 = DL_GPIO_readPins(Grey_Sensor_PIN_18_PORT,Grey_Sensor_PIN_18_PIN);
	bool L4 = DL_GPIO_readPins(Grey_Sensor_PIN_8_PORT,Grey_Sensor_PIN_8_PIN);
	
	
	
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0 && Count_NUm == 0)
	{
		DL_GPIO_setPins(Led_PORT,Led_PIN_7_PIN);
		DL_GPIO_clearPins(WulaWula_PORT,WulaWula_PIN_2_PIN);
		
		Count_NUm = Count_NUm + 1;//此时Count_NUm为1
	    Now_target=0;
	}
	
	if((L4 == 0 || L3 == 0 || L2 == 0 || L1 == 0 || R1 == 0 || R2 == 0 || R3 == 0 || R4 == 0 ) && (Count_NUm == 1))
	{
		DL_GPIO_setPins(Led_PORT,Led_PIN_7_PIN);
		DL_GPIO_clearPins(WulaWula_PORT,WulaWula_PIN_2_PIN);
		
		Count_NUm =  Count_NUm + 1;//此时Count_NUm为2
		Now_target=-180;
	}
	
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0 && (Count_NUm == 2))
	{
		DL_GPIO_setPins(Led_PORT,Led_PIN_7_PIN);
		DL_GPIO_clearPins(WulaWula_PORT,WulaWula_PIN_2_PIN);
		
		Count_NUm = Count_NUm + 1;//此时Count_NUm为3
	}
	
	if((L4 == 0 || L3 == 0 || L2 == 0 || L1 == 0 || R1 == 0 || R2 == 0 || R3 == 0 || R4 == 0 ) && (Count_NUm == 3))
	{
		DL_GPIO_setPins(Led_PORT,Led_PIN_7_PIN);
		DL_GPIO_clearPins(WulaWula_PORT,WulaWula_PIN_2_PIN);
		
		Count_NUm = Count_NUm + 1;//此时Count_NUm为4
		Now_target=0;
	}
	
	if(L4 > 0 && L3 > 0 && L2 > 0 && L1 > 0 && R1 > 0 && R2 > 0 && R3 > 0 && R4 > 0 && (Count_NUm == 4))
	{
		DL_GPIO_setPins(Led_PORT,Led_PIN_7_PIN);
		DL_GPIO_clearPins(WulaWula_PORT,WulaWula_PIN_2_PIN);
		
		Count_NUm = Count_NUm + 1;//此时Count_NUm为5
	}
	
	if(Count_NUm == 5)
	{
				//设置电机初始方向
		DL_GPIO_clearPins(Motor_Left_PORT,Motor_Left_PIN_23_PIN);//B向
		DL_GPIO_clearPins(Motor_Left_PORT,Motor_Left_PIN_24_PIN);//A向
		
		DL_GPIO_clearPins(Motor_Right_PORT,Motor_Right_PIN_21_PIN);//B向
		DL_GPIO_clearPins(Motor_Right_PORT,Motor_Right_PIN_22_PIN);//A向
	}


	//1白2黑3白4黑。。。。。。




}

