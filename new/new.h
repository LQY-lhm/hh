#ifndef __NEW_H_
#define __NEW_H_

#include "main.h"
#include <stdio.h>

extern volatile float temperature;
extern volatile float humidity;
extern volatile uint16_t CO2;
extern volatile uint16_t PM2_5;
extern volatile uint16_t PM10;
extern volatile uint16_t LigLux;
extern volatile float soli_temperature;
extern volatile float soli_humidity;
 
void Get_Temp_Data(void);
void Get_Humi_Data(void);
void Get_CO2_Data(void);
void Get_PM2_5_Data(void);
void Get_PM10_Data(void);
void Get_Liglux_Data(void);
void Get_SoliTemperature_Data(void);
void Get_SoliHumidity_Data(void);

	 
#endif 

