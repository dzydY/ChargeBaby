#ifndef __BATTERY_H
#define __BATTERY_H

#include <stdint.h>
#include "main.h"
typedef enum
{
    BATTERY_DISCHARGING = 0,  // 放电
    BATTERY_CHARGING,         // 充电
    BATTERY_STANDBY,          // 待机
    BATTERY_SHUTDOWN          // 关机
} Battery_State_t;

void Battery_Init(void);
void Battery_Simulate(void);
uint8_t Battery_Get_Percent(void);
void Battery_Set_Charging(uint8_t state);
void Battery_Read_Charging_State(void); //判断是否充电
void Battery_Read_Load_State(void);     //判断是否放电
Battery_State_t Battery_Get_State(void);
#endif
