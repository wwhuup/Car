#ifndef __MOTOR_H
#define __MOTOR_H


void Motor_Init(void);
void Set_MotorA_Speed(int16_t speed);
void Set_MotorB_Speed(int16_t speed);
void Motor_Turn(int16_t S1,int16_t S2);
	
#endif
