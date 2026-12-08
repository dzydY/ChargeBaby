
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
void BSP_PWM_StopAll(void)
{
    // 1. 先将五路 LED 占空比设置为 0
    for (uint8_t i = 0; i < 5; i++)
    {
        LED_Set_PWM(i, 0);
    }

    // 2. 停止 TIM2 的四路 PWM
    HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_3);
    HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_4);

    // 3. 停止 TIM3 的一路 PWM
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);

    // 4. 关闭定时器外设时钟
    __HAL_RCC_TIM2_CLK_DISABLE();
    __HAL_RCC_TIM3_CLK_DISABLE();
}
void BSP_PWM_StartAll(void)
{
    // 1. 重新开启定时器外设时钟
    __HAL_RCC_TIM2_CLK_ENABLE();
    __HAL_RCC_TIM3_CLK_ENABLE();

    // 2. 重新启动五路 PWM
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);

    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
}

