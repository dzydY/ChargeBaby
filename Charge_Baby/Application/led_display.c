#include "led_display.h"
#include "bsp_pwm.h"

void LED_Display_Battery(uint8_t percent)
{
    uint8_t full_led;   //已经完全点亮灯的个数
    uint8_t remainder;  //72 % 20 = 12 
    uint16_t pwm;       // （12/20）*500

    if (percent > 100) percent = 100;

    full_led = percent / 20;   
    remainder = percent % 20;
    pwm = remainder * 500 / 20;

		
    for (uint8_t i = 0; i < 5; i++)
    {
        if (i < full_led)
        {
            LED_Set_PWM(i, 500);
        }
        else if (i == full_led && remainder != 0)
        {
            LED_Set_PWM(i, pwm);
        }
        else
        {
            LED_Set_PWM(i, 0);
        }
    }
}
void LED_Breathing(void)
{
    static uint16_t pwm = 0;
    static uint8_t direction = 1;
    static uint32_t tick = 0;

    if (HAL_GetTick() - tick >= 10)
    {
        tick = HAL_GetTick();

        if (direction == 1)
        {
            pwm += 5;

            if (pwm >= 500)
            {
                pwm = 500;
                direction = 0;
            }
        }
        else
        {
            pwm -= 5;

            if (pwm == 0)
            {
                direction = 1;
            }
        }

        for (uint8_t i = 0; i < 5; i++)
        {
            LED_Set_PWM(i, pwm);
        }
    }
}
