#include "stdio.h"
#include "usart.h"
#include "string.h"
#include "modbus_rtu.h"
#include "main.h"
#include "onenet_data.h"

volatile float temperature=0;
volatile float humidity=0;
volatile uint16_t CO2=0;
volatile uint16_t PM2_5=0;
volatile uint16_t PM10=0;
volatile uint16_t LigLux=0;
volatile float soli_temperature=0;
volatile float soli_humidity=0;
	

void Get_Temp_Data(void)
{
    uint8_t temp[8] = {0x01,0x03,0x00,0x04,0x00,0x01,0xC5,0xCB};
    memcpy(Modbus_Packet, temp, sizeof(temp));
    Usart1_Send_TxPacket();

    uint32_t timeout = HAL_GetTick() + 1000; 
    while (!modbus_new_data && (HAL_GetTick() < timeout));
    if (modbus_new_data) {
        modbus_new_data = 0;
				temperature=(int)modbus_value/10.0f;
		}
}

void Get_Humi_Data(void)
{
	 uint8_t huim[8] = {0x01,0x03,0x00,0x05,0x00,0x01,0x94,0x0B};
    memcpy(Modbus_Packet, huim, sizeof(huim));
    Usart1_Send_TxPacket();

    uint32_t timeout = HAL_GetTick() + 1000; 
    while (!modbus_new_data && (HAL_GetTick() < timeout));
    if (modbus_new_data) {
        modbus_new_data = 0;
				humidity=(int)modbus_value/10.0f;
		}
}

void Get_CO2_Data(void)
{
	 uint8_t co2[8] = {0x01,0x03,0x00,0x03,0x00,0x01,0x74,0x0A};
    memcpy(Modbus_Packet, co2, sizeof(co2));
    Usart1_Send_TxPacket();

    uint32_t timeout = HAL_GetTick() + 1000; 
    while (!modbus_new_data && (HAL_GetTick() < timeout));
    if (modbus_new_data) {
        modbus_new_data = 0;
				CO2=modbus_value;
		}
}

void Get_PM2_5_Data(void)
{
	uint8_t pm25[8] = {0x01,0x03,0x00,0x01,0x00,0x01,0xD5,0xCA};
    memcpy(Modbus_Packet, pm25, sizeof(pm25));
    Usart1_Send_TxPacket();

    uint32_t timeout = HAL_GetTick() + 1000; 
    while (!modbus_new_data && (HAL_GetTick() < timeout));
    if (modbus_new_data) {
        modbus_new_data = 0;
				PM2_5=modbus_value;
		}
}

void Get_PM10_Data(void)
{
	uint8_t pm10[8] = {0x01,0x03,0x00,0x07,0x00,0x01,0x35,0xCB};
    memcpy(Modbus_Packet, pm10, sizeof(pm10));
    Usart1_Send_TxPacket();

    uint32_t timeout = HAL_GetTick() + 1000; 
    while (!modbus_new_data && (HAL_GetTick() < timeout));
    if (modbus_new_data) {
        modbus_new_data = 0;
				PM10=modbus_value;
		}
}

void Get_Liglux_Data(void)
{
	uint8_t liglx[8] = {0x03,0x03,0x00,0x07,0x00,0x01,0x34,0x29};
    memcpy(Modbus_Packet, liglx, sizeof(liglx));
    Usart1_Send_TxPacket();

    uint32_t timeout = HAL_GetTick() + 1000; 
    while (!modbus_new_data && (HAL_GetTick() < timeout));
    if (modbus_new_data) {
        modbus_new_data = 0;
				LigLux=modbus_value;
		}
}
	
void Get_SoliTemperature_Data(void)
{
	 uint8_t soli_temp[8] = {0x02,0x03,0x00,0x00,0x00,0x01,0x84,0x39};
    memcpy(Modbus_Packet, soli_temp, sizeof(soli_temp));
    Usart1_Send_TxPacket();

    uint32_t timeout = HAL_GetTick() + 1000; 
    while (!modbus_new_data && (HAL_GetTick() < timeout));
    if (modbus_new_data) {
        modbus_new_data = 0;
				soli_temperature=(int)modbus_value/10.0f;
		}
}

void Get_SoliHumidity_Data(void)
{
	uint8_t soli_huim[8] = {0x02,0x03,0x00,0x01,0x00,0x01,0xD5,0xF9};
    memcpy(Modbus_Packet, soli_huim, sizeof(soli_huim));
    Usart1_Send_TxPacket();

    uint32_t timeout = HAL_GetTick() + 1000; 
    while (!modbus_new_data && (HAL_GetTick() < timeout));
    if (modbus_new_data) {
        modbus_new_data = 0;
				soli_humidity=(int)modbus_value/10.0f;
		}
}


