#include "stm32f10x.h"                  // Device header
#include   "Motor.h"
#include "Delay.h"

#define GPIO_Pin_M   GPIO_Pin_5
#define GPIO_Pin_L   GPIO_Pin_6
#define GPIO_Pin_R   GPIO_Pin_4//GPIOB

extern uint8_t Trace1_Mode;
uint32_t Trace1_Count;
uint32_t Trace2_Count;

static inline uint8_t Read_TCRT_M(void) { return GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_M) == 1; }//中间
static inline uint8_t Read_TCRT_L(void) { return GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_L) == 1; }//左边
static inline uint8_t Read_TCRT_R(void) { return GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_R) == 1; }//右边

void TCRT5000_Init(void) // 初始化
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_M |GPIO_Pin_L |GPIO_Pin_R;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;  // 上拉输入
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
}

 void Trace1_SetMode(uint8_t Mode)//获取trace1模式
{
	Trace1_Mode = Mode;
	Trace1_Count = 0;
}

//void Trace2_SetMode(uint8_t Mode)//获取trace2模式
//{
//	if (Mode != Trace2_Mode)
//	{
//		Trace2_Mode = Mode;
//		Trace2_Count = 0;
//	}
//}

void Trace1(int16_t Speed) //循迹函数  一直转圈
{//设置一个固定值,通过加减的方式实现电机差速，实现转动
	const  uint16_t S1=13 ;//左转
	const uint16_t S2=19;//全白调整速度
	const uint16_t S3=11 ;//右转
	const uint16_t S4=10;//如果中间检测到1给轻微转向速度
	
	uint8_t M = Read_TCRT_M();
    uint8_t L = Read_TCRT_L();
    uint8_t R = Read_TCRT_R();
	
	//检测到黑线为1，实际小车接线转向反向
	if (L && M && R) {
        Motor_Turn(Speed+S2,Speed-S2); // 直行全黑
        return;
    }
	
	if (M) { // 中间传感器检测到黑线
        if (L && !R) //左110
			Motor_Turn(Speed+S4 , Speed-S4 );
        else if (!L && R) //右011
			Motor_Turn(Speed-S4, Speed+S4 ); 
        else if(!L && !R)//010给左转
			Motor_Turn(Speed+S4, Speed-S4); // 左转
    } 
    else if (L) { // 仅左传感器检测到黑线（左转）100 101
        Motor_Turn(Speed+S1 , Speed-S1);
    } 
    else if (R) { // 仅右传感器检测到黑线（右转）001
        Motor_Turn(Speed-S3, Speed+S3 );
    } 
    else { 
        Motor_Turn(Speed+S2,Speed-S2); //继续转圈
		//Motor_Turn(Speed,0); //全白，让一边停止，另一边转圈找回黑线
    }
}//读引脚函数  GPIO_ReadInputDataBit(GPIOx,GPIO_Pin_M)==0

void Trace2(int16_t Speed) //循迹函数  a到b停止
{//设置一个固定值,通过加减的方式实现电机差速，实现转动
	const  uint16_t S1=13;//左转
	const uint16_t S2=17;//全白调整速度
	const uint16_t S3=10;//右转
	const uint16_t S4=7;//如果中间检测到1给轻微转向速度
	
	uint8_t M = Read_TCRT_M();
    uint8_t L = Read_TCRT_L();
    uint8_t R = Read_TCRT_R();
	
	//检测到黑线为1，实际小车接线转向反向
	if (L && M && R) {
        Motor_Turn(0,0); // 全黑停止
		return;
    }
	
	if (M) { // 中间传感器检测到黑线
        if (L && !R) //左110
			Motor_Turn(Speed+S4 , Speed-S4);
        else if (!L && R) //右011
			Motor_Turn(Speed-S4, Speed+S4 ); 
        else if(!L && !R)//010给左转
			Motor_Turn(Speed+S4, Speed-S4); // 左转
    } 
    else if (L) { // 仅左传感器检测到黑线（左转）100 101
        Motor_Turn(Speed+S1 , Speed-S1);
    } 
    else if (R) { // 仅右传感器检测到黑线（右转）001
        Motor_Turn(Speed-S3, Speed+S3 );
    } 
    else { 
        Motor_Turn(Speed+S2,Speed-S2); //继续转圈
		//Motor_Turn(Speed,0); //全白，让一边停止，另一边转圈找回黑线
    }
}//读引脚函数  GPIO_ReadInputDataBit(GPIOx,GPIO_Pin_M)==0

void Trace_Tick(void)
{
	if(Trace1_Mode == 1)//小车延时40秒后自启动，
	{
		
		Trace1_Count ++;
		Trace1_Count %= 1000000;//10000s
		
		if(Trace1_Count <= 1500)
		{
			Trace2(65); 
		}
		else if(Trace1_Count > 1500)//小车启动超过3秒后停止
		{
			Motor_Turn(0,0); 
		}
	}//Mode0小车不需要按键从零开始延时，从a到b后停止
	
//	else if(Trace1_Mode == 1)//模式1
//	{
//		Trace1_Count ++;
//		Trace1_Count %= 1000000;
//		
//		if(Trace1_Count < 400)//延时后开始行走 
//		{
//			Motor_Turn(0,0); 
//		}
//		else 
//		{
//			Trace1(75);
//		}
//	}
}
