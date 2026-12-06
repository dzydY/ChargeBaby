#ifndef __BATTERY_H
#define __BATTERY_H

#include "main.h"
void Battery_Init(void);
void Battery_Simulate(void);
uint8_t Battery_Get_Percent(void);
void Battery_Set_Charging(uint8_t state);
#endif
