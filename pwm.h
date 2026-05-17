#ifndef __PWM_H
#define __PWM_H

#include "stm32f4xx.h"

extern uint16_t current_arr;
extern uint16_t current_psc;

void TIM3_PWM_Init(uint16_t arr, uint16_t psc);
void KEY_Init(void);
void PWM_Set_Frequency(uint16_t arr, uint16_t psc);
void PWM_Set_DutyCycle(uint16_t ccr);
uint16_t PWM_Get_DutyCycle(void);

#endif
