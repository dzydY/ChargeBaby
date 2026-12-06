#include "main.h"
#include "key.h"



uint8_t PowerKey_Scan(void)
{
    static GPIO_PinState last_raw = GPIO_PIN_RESET;
    static GPIO_PinState stable_state = GPIO_PIN_RESET;
    static uint32_t change_tick = 0;

    GPIO_PinState current_raw;

    current_raw = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12);

    if (current_raw != last_raw)
    {
        last_raw = current_raw;
        change_tick = HAL_GetTick();
    }

    if ((HAL_GetTick() - change_tick >= 20) &&
        (current_raw != stable_state))
    {
        stable_state = current_raw;

        // 高电平代表按下
        if (stable_state == GPIO_PIN_SET)
        {
            return 1;
        }
    }

    return 0;
}
