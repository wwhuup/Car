#ifndef __TCRT_H
#define __TCRT_H

void TCRT5000_Init(void);
void Trace1(int16_t Speed);
void Trace2(int16_t Speed);
void Trace1_SetMode(uint8_t Mode);
void Trace2_SetMode(uint8_t Mode);
void Trace_Tick(void);

#endif
