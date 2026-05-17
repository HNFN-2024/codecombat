#include "stm32f4xx_it.h"
#include "pwm.h"

extern void delay_ms(uint32_t ms);

#define FREQ_STEP_PSC 1
#define FREQ_STEP_ARR 100
#define DUTY_STEP 10
#define MAX_CCR 999

void EXTI9_5_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line8) != RESET)
    {
        delay_ms(50);
        if (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_8) == Bit_RESET)
        {
            uint16_t new_psc = current_psc - FREQ_STEP_PSC;
            if (new_psc >= 1)
            {
                PWM_Set_Frequency(current_arr, new_psc);
            }
            else if (current_arr > FREQ_STEP_ARR)
            {
                PWM_Set_Frequency(current_arr - FREQ_STEP_ARR, 0);
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line8);
    }

    if (EXTI_GetITStatus(EXTI_Line9) != RESET)
    {
        delay_ms(50);
        if (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_9) == Bit_RESET)
        {
            PWM_Set_Frequency(current_arr, current_psc + FREQ_STEP_PSC);
        }
        EXTI_ClearITPendingBit(EXTI_Line9);
    }
}

void EXTI15_10_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line10) != RESET)
    {
        delay_ms(50);
        if (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_10) == Bit_RESET)
        {
            uint16_t current_duty = PWM_Get_DutyCycle();
            if (current_duty + DUTY_STEP <= MAX_CCR)
            {
                PWM_Set_DutyCycle(current_duty + DUTY_STEP);
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line10);
    }

    if (EXTI_GetITStatus(EXTI_Line11) != RESET)
    {
        delay_ms(50);
        if (GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_11) == Bit_RESET)
        {
            uint16_t current_duty = PWM_Get_DutyCycle();
            if (current_duty >= DUTY_STEP)
            {
                PWM_Set_DutyCycle(current_duty - DUTY_STEP);
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line11);
    }
}
