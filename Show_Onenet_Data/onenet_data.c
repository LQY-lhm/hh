#include "usart.h"
#include "modbus_rtu.h"
#include "onenet.h"
#include "string.h"
#include "new.h"

#define CLIENT_ID    "MqttTest"      
#define USER_NAME    "aCoQT62j4E"     
#define PASSWORD     "version=2018-10-31&res=products%2FaCoQT62j4E%2Fdevices%2FMqttTest&et=1806252680&method=md5&sign=wUsA1phVE2jTNBrxXTD0Pw%3D%3D"


void Send_Temp_Data(void)
{
    char mqtt_send[256];
    char mqtt_data[256];
        
        int data_len = snprintf(mqtt_data, sizeof(mqtt_data),
            "{\"id\":\"1234\",\"version\":\"1.0\",\"params\":{\"CurrentTemperature\":{\"value\":%.1f}}}\r\n",
            temperature);   

        
        snprintf(mqtt_send, sizeof(mqtt_send),
            "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/post\",0,0,0,%d\r\n",
            USER_NAME, CLIENT_ID, data_len);

				HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_send, strlen(mqtt_send), 1000);
        HAL_Delay(200);
        HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_data, data_len, 1000);
    
}



void Send_Humi_Data(void)
{
    char mqtt_send[256];
    char mqtt_data[256];
	
	
        int data_len = snprintf(mqtt_data, sizeof(mqtt_data),
            "{\"id\":\"1234\",\"version\":\"1.0\",\"params\":{\"RelativeHumidity\":{\"value\":%.1f}}}\r\n",
            humidity);   

        
        snprintf(mqtt_send, sizeof(mqtt_send),
            "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/post\",0,0,0,%d\r\n",
            USER_NAME, CLIENT_ID, data_len);

				HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_send, strlen(mqtt_send), 1000);
        HAL_Delay(200);
        HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_data, data_len, 1000);
         
}



void Send_CO2_Data(void)
{
    char mqtt_send[256];
    char mqtt_data[256];
		

        int data_len = snprintf(mqtt_data, sizeof(mqtt_data),
            "{\"id\":\"1234\",\"version\":\"1.0\",\"params\":{\"CO2Value\":{\"value\":%d}}}\r\n",
            CO2);   

        
        snprintf(mqtt_send, sizeof(mqtt_send),
            "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/post\",0,0,0,%d\r\n",
            USER_NAME, CLIENT_ID, data_len);

				HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_send, strlen(mqtt_send), 1000);
        HAL_Delay(200);
        HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_data, data_len, 1000);
        
}



void Send_PM2_5_Data(void)
{
    char mqtt_send[256];
    char mqtt_data[256];
		
        
        int data_len = snprintf(mqtt_data, sizeof(mqtt_data),
            "{\"id\":\"1234\",\"version\":\"1.0\",\"params\":{\"PM2D5\":{\"value\":%d}}}\r\n",
            PM2_5);   

        
        snprintf(mqtt_send, sizeof(mqtt_send),
            "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/post\",0,0,0,%d\r\n",
            USER_NAME, CLIENT_ID, data_len);

				HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_send, strlen(mqtt_send), 1000);
        HAL_Delay(200);
        HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_data, data_len, 1000);
        
}



void Send_PM10_Data(void)
{
    char mqtt_send[256];
    char mqtt_data[256];
		
   
        int data_len = snprintf(mqtt_data, sizeof(mqtt_data),
            "{\"id\":\"1234\",\"version\":\"1.0\",\"params\":{\"PM10\":{\"value\":%d}}}\r\n",
            PM10);   

        
        snprintf(mqtt_send, sizeof(mqtt_send),
            "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/post\",0,0,0,%d\r\n",
            USER_NAME, CLIENT_ID, data_len);

				HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_send, strlen(mqtt_send), 1000);
        HAL_Delay(200);
        HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_data, data_len, 1000);
        
}




void Send_Liglux_Data(void)
{
    char mqtt_send[256];
    char mqtt_data[256];
		
 
        int data_len = snprintf(mqtt_data, sizeof(mqtt_data),
            "{\"id\":\"1234\",\"version\":\"1.0\",\"params\":{\"LightLux\":{\"value\":%d}}}\r\n",
            LigLux);   

        
        snprintf(mqtt_send, sizeof(mqtt_send),
            "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/post\",0,0,0,%d\r\n",
            USER_NAME, CLIENT_ID, data_len);

				HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_send, strlen(mqtt_send), 1000);
        HAL_Delay(200);
        HAL_UART_Transmit(&huart2, (uint8_t*)mqtt_data, data_len, 1000);
        
}

