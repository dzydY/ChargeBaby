
#include "main.h"
#include "tim.h"
#include "bsp_pwm.h"
void LED_Set_PWM(uint8_t id,uint16_t pwm)//设置pwm呼吸灯
{
	if(pwm > 500)
	{
		pwm=500;
	}
	switch(id)
	{
		case 0:
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,pwm);
			break;
		case 1:
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2,pwm);
			break;
		case 2:
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_3,pwm);
			break;
		case 3:
			__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_4,pwm);
			break;
		case 4:
			__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,pwm);
			break;
		default:
			break;
	}
}

