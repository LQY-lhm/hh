#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "stdio.h"
#include "ml307r.h"
#include "onenet.h"
#include "modbus_rtu.h"
#include "onenet_data.h"
#include "string.h"
#include "onenet_control.h"
#include "new.h"
#include "auto_control.h"
#include "oled.h"
#include "oled_show.h"
#include "key.h"

int menu_flag=0;

void SystemClock_Config(void);

void Key_Pressed_Callback(void)
{
		OLED_Clear();
    menu_flag++;
		if(menu_flag==2)
		{
			menu_flag=0;
		}
		switch(menu_flag)
		{
			case 0:
				Show_Menu_One();
				break;
			
			case 1:
				Show_Menu_Two();
				break;
		}
		
}

int main(void)
{
	HAL_Init();
	SystemClock_Config();
	
	MX_GPIO_Init();
	MX_TIM2_Init();
	MX_USART1_UART_Init();
	MX_USART2_UART_Init();
	
	OLED_Init();
	OLED_Clear();
	OLED_ShowString(10, 24, (u8*)"Connecting....", 16, 1);
	OLED_Refresh();
	
	KEY_Init();
	KEY_SetCallback(Key_Pressed_Callback);
	
	ML307R_Init();
	ML307R_Connect_Onenet();
	ML307R_Topic_Subscription();
	ML307R_Topic_Subs();
	ONENET_Init(&huart2);
	Modbus_RTU_Init();
	
	HAL_TIM_Base_Start_IT(&htim2);
	
	OLED_Clear();
	
	while (1)
	{
		Get_Temp_Data();
		Get_Humi_Data();
		Get_CO2_Data();
		Get_PM10_Data();
		Get_PM2_5_Data();
		Get_Liglux_Data();
		Get_SoliTemperature_Data();
		Get_SoliHumidity_Data();
		
		ONENET_Process();
		
		if(TIM2_Upload_Flag)
		{
			Send_Temp_Data();
			Send_Humi_Data();
			Send_CO2_Data();
			Send_PM10_Data();
			Send_PM2_5_Data();
			Send_Liglux_Data();
			Get_SoliTemperature_Data();
			Get_SoliHumidity_Data();
			
			TIM2_Upload_Flag = 0;
		}
		
		switch(menu_flag)
		{
			case 0:
				Show_Menu_One();
				break;
			
			case 1:
				Show_Menu_Two();
				break;
		}
		
		switch(Auto_flag)
		{
			case 1:
				Auto_Control();
			break;
		}
	}
}

void SystemClock_Config(void)
{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
	__HAL_RCC_PWR_CLK_ENABLE();
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	RCC_OscInitStruct.PLL.PLLM = 4;
	RCC_OscInitStruct.PLL.PLLN = 168;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
	RCC_OscInitStruct.PLL.PLLQ = 4;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{
		Error_Handler();
	}
	
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
						  |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
	{
		Error_Handler();
	}
}

void Error_Handler(void)
{
	
}

#ifdef  USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{ 
}
#endif
