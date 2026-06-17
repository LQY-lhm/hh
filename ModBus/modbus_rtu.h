#ifndef __MODBUS_RTU_H
#define __MODBUS_RTU_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

extern volatile uint16_t modbus_value;
extern volatile uint8_t  modbus_new_data;

void Modbus_RTU_Init(void);
void Modbus_UART_RxCpltCallback(UART_HandleTypeDef *huart);

#endif
