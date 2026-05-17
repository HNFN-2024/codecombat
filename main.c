#include "stm32f4xx.h"
#include "delay.h"
#include "pwm.h"

int main(void)
{
    delay_init();
    TIM3_PWM_Init(524, 0);
    PWM_Set_DutyCycle(262);
    KEY_Init();

    while(1)
    {
    }
}
