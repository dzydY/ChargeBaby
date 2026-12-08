#ifndef __BSP_PWM_H
#define __BSP_PWM_H
#include <stdint.h>
void LED_Set_PWM(uint8_t id,uint16_t pwm);
void BSP_PWM_StopAll(void);
void BSP_PWM_StartAll(void);
#endif
