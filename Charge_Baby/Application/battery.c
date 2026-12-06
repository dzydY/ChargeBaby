#include "battery.h"

static uint8_t battery_percent = 50;
static uint8_t charging_state = 0;//0 放电   1 充电
static uint8_t load_state = 0;// 负载接入状态：1接入，0未接入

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
        Battery_Set_Charging(1);//读取PB13的INput 如果高电平 充电
    }
    else
    {
        Battery_Set_Charging(0);//低电平 放电
    }
}
void Battery_Read_Load_State(void)
{
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_SET)//读取PB14 的INput 如果高电平 有负载接入
    {
        load_state = 1;
    }
    else
    {
        load_state = 0; //低电平 无
    }
}
Battery_State_t Battery_Get_State(void)
{
    if (charging_state == 1)
    {
        return BATTERY_CHARGING;
    }
    else if (load_state == 1)
    {
        return BATTERY_DISCHARGING;
    }
    else
    {
        return BATTERY_STANDBY;
    }
}


void Battery_Simulate(void)
{
    if (HAL_GetTick() - battery_tick >= 1000)
    {
        battery_tick = HAL_GetTick();

        if (charging_state == 1)
        {
            if (battery_percent < 100)
                battery_percent++;
        }
        else if (load_state == 1)
        {
            if (battery_percent > 0)
                battery_percent--;
        }
        // 两者都没有接入，电量保持不变
    }
}


uint8_t Battery_Get_Percent(void)
{
    return battery_percent;
}
