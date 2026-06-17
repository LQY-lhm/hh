#include "oled_show.h"
#include "oled.h"
#include "new.h"
#include "string.h"

void Show_Menu_One(void)
{
	char temp_str[10];
	sprintf(temp_str,"%.1f",temperature);
	OLED_ClearArea(56, 0, 120, 15);
	OLED_ShowString(0,0,(u8*)"Temp:",16,1);
	OLED_ShowString(56,0,(u8*)temp_str,16,1);
	OLED_ShowString(104,0,(u8*)"C",16,1);
	
	char humi_str[10];
	sprintf(humi_str,"%.1f",humidity);
	OLED_ClearArea(56, 16, 120, 31);
	OLED_ShowString(0,16,(u8*)"Humi:",16,1);
	OLED_ShowString(56,16,(u8*)humi_str,16,1);
	OLED_ShowString(104,16,(u8*)"%",16,1);
	
	OLED_ClearArea(48, 32, 120, 47);
	OLED_ShowString(0,32,(u8*)"CO2:",16,1);
	OLED_ShowNum(48,32,CO2,5,16,1);
	OLED_ShowString(104,32,(u8*)"PPM",16,1);
	
	OLED_ClearArea(64, 48, 120, 63);
	OLED_ShowString(0,48,(u8*)"PM2.5:",16,1);
	OLED_ShowNum(64,48,PM2_5,4,16,1);
	OLED_ShowString(96,48,(u8*)"ug",16,1);
	
	OLED_Refresh();
}

void Show_Menu_Two(void)
{
	char soli_temp_str[10];
	sprintf(soli_temp_str,"%.1f",soli_temperature);
	OLED_ClearArea(56, 0, 120, 15);
	OLED_ShowString(0,0,(u8*)"SoTemp:",16,1);
	OLED_ShowString(66,0,(u8*)soli_temp_str,16,1);
	OLED_ShowString(104,0,(u8*)"C",16,1);
	
	char soli_humi_str[10];
	sprintf(soli_humi_str,"%.1f",soli_humidity);
	OLED_ClearArea(56, 16, 120, 31);
	OLED_ShowString(0,16,(u8*)"SoHumi:",16,1);
	OLED_ShowString(66,16,(u8*)soli_humi_str,16,1);
	OLED_ShowString(104,16,(u8*)"%",16,1);
	
	OLED_ClearArea(48, 32, 120, 47);
	OLED_ShowString(0,32,(u8*)"Lilx:",16,1);
	OLED_ShowNum(48,32,LigLux,5,16,1);
	OLED_ShowString(104,32,(u8*)"lx",16,1);
	
	OLED_ClearArea(64, 48, 120, 63);
	OLED_ShowString(0,48,(u8*)"PM10:",16,1);
	OLED_ShowNum(64,48,PM10,4,16,1);
	OLED_ShowString(96,48,(u8*)"ug",16,1);
	
	OLED_Refresh();
	
	
}

