#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "tcrt.h" 
#include "Timer.h"
#include "switch.h"

uint8_t KeyNum;
uint8_t Trace1_Mode; 
volatile uint32_t tim3_counter = 0;

int main(void)
{
	Motor_Init();
	TCRT5000_Init();
	Timer_Init();
	switch_Init();
	
	uint8_t last_switch_state = 1; // 默认高电平
	
	//Delay_ms(34000);//延时时间自启动

	while (1)
	{
		
		uint8_t current_switch_state = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1);
		if (tim3_counter >= 45080){//定时器定时时间
				if (last_switch_state == 1 && GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0) {
					Trace1_SetMode(1);
				}
				last_switch_state = current_switch_state;
				
				if( GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==0){
					Trace1(85); 
				}
			}
		else {
			__WFI();//进入睡眠模式
		}
	}			
}
 
void TIM3_IRQHandler(void)//1ms进一次中断
{
	if(TIM_GetITStatus(TIM3,TIM_IT_Update)==SET)
	{
		tim3_counter ++;
		Trace_Tick();
		TIM_ClearITPendingBit(TIM3,TIM_IT_Update);
	}
}

