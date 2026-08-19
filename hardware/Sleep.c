#include "stm32f10x.h"                  // Device header

void EnterSleepMode(void) {
    // 1. 确保 PWR 时钟已启用
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
 
    // 2. 进入睡眠模式（WFI: Wait For Interrupt）
    PWR_EnterSleepMode(PWR_Regulator_ON, PWR_SLEEPEntry_WFI);
}