#ifndef __LED_DISPLAY_H
#define __LED_DISPLAY_H
#include <stdint.h>
#include "main.h"
void LED_Display_Battery(uint8_t percent);
void LED_Breathing(void);
void LED_Low_Battery_Blink(uint8_t percent);
#endif
