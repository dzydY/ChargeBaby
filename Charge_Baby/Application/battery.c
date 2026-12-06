#include "battery.h"

static uint8_t battery_percent = 50;
static uint8_t charging_state = 0;
static uint32_t battery_tick = 0;


void Battery_Init(void)
{
    battery_percent = 50;
    charging_state = 0;                 //0 放电   1 充电
    battery_tick = HAL_GetTick();
}


void Battery_Set_Charging(uint8_t state) //0  1
{
    charging_state = state;
}
void Battery_Read_Charging_State(void)
{
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_SET)
    {
        Battery_Set_Charging(1);
    }
    else
    {
        Battery_Set_Charging(0);
    }
}



void Battery_Simulate(void)
{
    if (HAL_GetTick() - battery_tick >= 1000)
    {
        battery_tick = HAL_GetTick(); //每秒更新一次

        if (charging_state == 1) //充电
        {
            if (battery_percent < 100)
            {
                battery_percent++;
            }
        }
        else//放电
        {
            if (battery_percent > 0)
            {
                battery_percent--;
            }
        }
    }
}


uint8_t Battery_Get_Percent(void)
{
    return battery_percent;
}
