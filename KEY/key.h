#ifndef __KEY_H
#define __KEY_H

#include "stm32f4xx_hal.h"

#define KEY_PIN GPIO_PIN_0
#define KEY_PORT GPIOA

#define KEY_PRESSED 1
#define KEY_RELEASED 0

void KEY_Init(void);
void KEY_SetCallback(void (*callback)(void));
uint8_t KEY_GetFlag(void);
void KEY_ClearFlag(void);

#endif
