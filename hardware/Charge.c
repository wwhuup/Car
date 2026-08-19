#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "tcrt.h"
#include "Timer.h"

volatile uint32_t Num = 0;
uint32_t stop_time = 0;
 
void Stop_ms(uint32_t ms) 
	{
		stop_time = Num + ms;    // 设置目标停止时间
		
		if (Num >= stop_time) 
			{	
				Motor_Turn(0, 0);    // 停止电机
			}
	}
	
void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
	{
		Num++;//每过1ms Num递增
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}
