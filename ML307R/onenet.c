#include "stdio.h"
#include "usart.h"
#include "string.h"


#define CLIENT_ID    "MqttTest"      
#define USER_NAME    "aCoQT62j4E"     
#define PASSWORD     "version=2018-10-31&res=products%2FaCoQT62j4E%2Fdevices%2FMqttTest&et=1811827814&method=md5&sign=bGdwBMJE6tKUlgo8MAvKwA%3D%3D"


void ML307R_Connect_Onenet(void)
{
    
    char mqtt_conn_cmd[256];
    
    snprintf(mqtt_conn_cmd, sizeof(mqtt_conn_cmd),
             "AT+MQTTCONN=0,\"183.230.40.96\",1883,\"%s\",\"%s\",\"%s\"\r\n",
             CLIENT_ID, USER_NAME, PASSWORD);
    

    HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_conn_cmd, strlen(mqtt_conn_cmd), 1000);
    HAL_Delay(3000);
}


void ML307R_Topic_Subscription(void)
{
    char mqtt_topic[256];
    
    snprintf(mqtt_topic, sizeof(mqtt_topic),
             "AT+MQTTSUB=0,\"$sys/%s/%s/thing/property/post/reply\",1\r\n",
             USER_NAME, CLIENT_ID);
    
    HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_topic, strlen(mqtt_topic), 1000);
    HAL_Delay(2000);
}

void ML307R_Topic_Subs(void)
{
    char mqtt_toP[256];
    
    snprintf(mqtt_toP, sizeof(mqtt_toP),
             "AT+MQTTSUB=0,\"$sys/%s/%s/thing/property/set\",1\r\n",
             USER_NAME, CLIENT_ID);
    
    HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_toP, strlen(mqtt_toP), 1000);
    HAL_Delay(2000);
}



void ML307R_Transmit_Data(void)
{
    char mqtt_send[256];
    char mqtt_data[256];
    
    
    snprintf(mqtt_send, sizeof(mqtt_send),
             "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/post\",0,0,0,133\r\n",
             USER_NAME, CLIENT_ID);
    
    HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_send, strlen(mqtt_send), 1000);
    HAL_Delay(200);
    
   
    snprintf(mqtt_data, sizeof(mqtt_data),
             "{\"id\":\"1234\",\"version\":\"1.0\",\"params\":{\"CurrentTemperature\":{\"value\":46},\"LightLux\":{\"value\":25},\"SoilMoisture\":{\"value\":35}}}\r\n");
    
    HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_data, strlen(mqtt_data), 1000);
    HAL_Delay(3000);
}
