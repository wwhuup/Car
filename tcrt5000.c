#include "stm32f10x.h"                  // Device header
#include   "Motor.h"

#define GPIO_Pin_M   GPIO_Pin_0
#define GPIO_Pin_L   GPIO_Pin_1
#define GPIO_PIn_R   GPIO_Pin_2

#define M			//中间
#define L			//左边
#define R	 		//右边

void TCRT5000_Init(void) // 初始化
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_M |GPIO_Pin_L |GPIO_Pin_R;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPD;  // 上拉输入
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
}

void Trace(int16_t Speed) //循迹函数
{
	const  S1=1;//设置一个固定值,通过加减的方式实现电机差速，实现转动
	if((M==1 && L==0 && R==0) || (M==0 && L==0 && R==0))//Go Striaght
	{
		Motor_turn(Speed,Speed);
	}
	else if((M==0 && L==1 && R==0) || (M==1 && L==1 && R==0)) //Turn Left
	{
		Motor_turn (Speed,Speed+S1);
	}
	else if((M==0 && L==0 && R==1) || (M==1 && L==0 && R==1))  //Turn Right
	{
		Motor_turn (Speed+S1,Speed);
	}
}