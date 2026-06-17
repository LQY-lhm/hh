#include "usart.h" 
#include "stdio.h"
#include "stm32f4xx_hal.h"                  
#include "stm32f4xx.h"                  
#include "ml307r.h"
 

#define host "gz-3-mqtt.iot-api.com"
#define Username "7yomn7ozpgkh9tvr"
#define Password "tjsyyR5bRV"

//初始化ML307R模块（测试）
void ML307R_Init(void)
{
	HAL_Delay(4000);
	printf("AT+MQTTDISC=0\r\n");
	HAL_Delay(3000);
	printf("AT\r\n");
	HAL_Delay(3000);
	printf("AT+CSQ\r\n");
	HAL_Delay(3000);
	printf("AT+CEREG?\r\n");
	HAL_Delay(3000);
	printf("AT+CIMI\r\n");
	HAL_Delay(3000);
	printf("AT+MREBOOT\r\n");
	HAL_Delay(3000);
	printf("AT+MQTTCFG=\"pingresp\",0,1\r\n");
	HAL_Delay(3000);
	printf("AT+MQTTCFG=\"clean\",0,1\r\n");
	HAL_Delay(3000);
}

//ML307R模块连接ThingsCloudde（使用MQTT协议）
void ML307R_Connect(void)
{
	printf("AT+MQTTCONN=0,\"%s\",1883,\"\",\"%s\",\"%s\"\r\n",host,Username,Password);
	HAL_Delay(3000);
}

//ThingsCloude订阅主题
void Topic_Subscription(void)
{
	printf("AT+MQTTSUB=0,\"attributes/response\",1\r\n");
	HAL_Delay(3000);
}

//发送数据到TingsCloude
void Transmit_Data(void)
{
	printf("AT+MQTTPUB=0,\"attributes\",0,0,0,36\r\n");
	HAL_Delay(100);
	printf("{\"temperature\":15.1,\"humidity\":35.1}\r\n");
	HAL_Delay(3000);
}

void Send_Data(void)
{
	Topic_Subscription();
	Transmit_Data();
}


