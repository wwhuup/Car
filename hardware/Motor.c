#include "stm32f10x.h"                  // Device header
#include "PWM.h"


void Motor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);		//开启GPIOA的时钟
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;    //将引脚初始化为推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_6 | GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);							
	
	PWM_Init();//初始化直流电机的底层PWM
	
}

void Set_MotorA_Speed(int16_t speed) {
    if (speed > 0) {
        GPIO_SetBits(GPIOA, GPIO_Pin_5);   // AIN1=1
        GPIO_ResetBits(GPIOA, GPIO_Pin_4); // AIN2=0
    } 
	else if (speed < 0) {
        GPIO_ResetBits(GPIOA, GPIO_Pin_5); // AIN1=0
        GPIO_SetBits(GPIOA, GPIO_Pin_4);   // AIN2=1
        speed = -speed;
    } 
	else {
        GPIO_ResetBits(GPIOA, GPIO_Pin_5); 
		GPIO_ResetBits(GPIOA, GPIO_Pin_4);//停止（刹车）
		
    } 										
       
    PWMA_SetCompare(speed);  // 设置PWM占空比
}

void Set_MotorB_Speed(int16_t speed){
    if (speed > 0) {
        GPIO_SetBits(GPIOA, GPIO_Pin_6);   // BIN1=1
        GPIO_ResetBits(GPIOA, GPIO_Pin_7); // BIN2=0
    } else if (speed < 0) {
        GPIO_ResetBits(GPIOA, GPIO_Pin_6); // BIN1=0
        GPIO_SetBits(GPIOA, GPIO_Pin_7);   // BIN2=1
        speed = -speed;
    } else {
        GPIO_ResetBits(GPIOA, GPIO_Pin_6); 
        GPIO_ResetBits(GPIOA, GPIO_Pin_7);// 停止（刹车）
    }
    PWMB_SetCompare(speed);  // 设置PWM占空比
}

 void Motor_Turn(int16_t S1,int16_t S2) //双电机差值转向
{
	GPIO_SetBits(GPIOA,GPIO_Pin_5);//tb6612ain2
	GPIO_ResetBits(GPIOA,GPIO_Pin_4);//ain3
	PWMA_SetCompare(S1);
	
	GPIO_SetBits(GPIOA,GPIO_Pin_6);//bin1
	GPIO_ResetBits(GPIOA,GPIO_Pin_7 );//bin2
	PWMB_SetCompare(S2);
	
}
//四个引脚连两个电机，设置差值然后进行转向，只有正转
//引脚重新设置
