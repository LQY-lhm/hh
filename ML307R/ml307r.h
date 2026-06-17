#ifndef __ML307R_H
#define __ML307R_H
#ifdef __cplusplus
 extern "C" {
#endif


#include "main.h"
#include <stdio.h>
 
void ML307R_Init(void);
void ML307R_Connect(void);
void Topic_Subscription(void);
void Transmit_Data(void);
void Send_Data(void);

#ifdef __cplusplus
}
#endif
#endif 
