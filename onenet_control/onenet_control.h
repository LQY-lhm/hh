#ifndef __ONENET_CONTROL_H
#define __ONENET_CONTROL_H
#ifdef __cplusplus
 extern "C" {
#endif

#include "main.h"
#include <stdio.h>
	 
extern volatile int Auto_flag;

void ONENET_Init(UART_HandleTypeDef *huart);
void ONENET_Process(void);

#ifdef __cplusplus
}
#endif
#endif
