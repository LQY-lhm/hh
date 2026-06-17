
#ifndef __usart_H
#define __usart_H
#ifdef __cplusplus
 extern "C" {
#endif


#include "main.h"
#include <stdio.h>


extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern uint8_t Modbus_Packet[];


void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);
void Usart1_Send_Array(uint8_t *Array,uint16_t Length);
void Usart1_Send_TxPacket(void);


#ifdef __cplusplus
}
#endif
#endif /*__ usart_H */

