#include "usart.h"
#include "modbus_rtu.h"
#include "stm32f4xx_it.h"
#include "onenet_control.h"
#include "usart.h"
#include "cJSON.h"
#include "string.h"
#include "gpio.h"

static UART_HandleTypeDef *g_huart2 = NULL;

#define RX_BUF_SIZE         512
static uint8_t  usart2_rx_buf[RX_BUF_SIZE];
static volatile uint16_t usart2_rx_cnt = 0;
static volatile uint8_t  rx_flag = 0;
volatile int Auto_flag=0;
static void JSON_Parse(const char *json);
static void Set_GPIO_Pin(uint16_t GPIO_Pin, uint8_t value);

void ONENET_Init(UART_HandleTypeDef *huart)
{
    g_huart2 = huart;
    usart2_rx_cnt = 0;
    rx_flag = 0;
    memset(usart2_rx_buf, 0, RX_BUF_SIZE);

    HAL_UART_Receive_IT(g_huart2, &usart2_rx_buf[usart2_rx_cnt], 1);
}

static void Set_GPIO_Pin(uint16_t GPIO_Pin, uint8_t value)
{
    if (value)
    {
        HAL_GPIO_WritePin(GPIOE, GPIO_Pin, GPIO_PIN_RESET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOE, GPIO_Pin, GPIO_PIN_SET);
    }
}

static void JSON_Parse(const char *json)
{
    cJSON *root = cJSON_Parse(json);
    if (root == NULL)
        return;

    cJSON *params = cJSON_GetObjectItem(root, "params");
    if (params != NULL)
    {
        cJSON *item;

        item = cJSON_GetObjectItem(params, "Hot");
        if (item != NULL && (item->type == cJSON_True || item->type == cJSON_False))
        {
            Set_GPIO_Pin(GPIO_PIN_7, (item->type == cJSON_True) ? 0 : 1);
        }

        item = cJSON_GetObjectItem(params, "Fan");
        if (item != NULL && (item->type == cJSON_True || item->type == cJSON_False))
        {
            Set_GPIO_Pin(GPIO_PIN_8, (item->type == cJSON_True) ? 0 : 1);
        }

        item = cJSON_GetObjectItem(params, "Len");
        if (item != NULL && (item->type == cJSON_True || item->type == cJSON_False))
        {
            Set_GPIO_Pin(GPIO_PIN_9, (item->type == cJSON_True) ? 0 : 1);
        }

        item = cJSON_GetObjectItem(params, "Shi");
        if (item != NULL && (item->type == cJSON_True || item->type == cJSON_False))
        {
            Set_GPIO_Pin(GPIO_PIN_10, (item->type == cJSON_True) ? 0 : 1);
        }

        item = cJSON_GetObjectItem(params, "Sui");
        if (item != NULL && (item->type == cJSON_True || item->type == cJSON_False))
        {
            Set_GPIO_Pin(GPIO_PIN_11, (item->type == cJSON_True) ? 0 : 1);
        }
				
				item = cJSON_GetObjectItem(params, "Auto");
        if (item != NULL && item->type == cJSON_True)
        {
           Auto_flag=1; 
        }
				 if (item != NULL && item->type == cJSON_False)
        {
           Auto_flag=0; 
        }
    }

    cJSON_Delete(root);
}

void ONENET_Process(void)
{
    // 由于控制指令已经在中断中处理，这里可以留空或用于其他处理
    // 保持函数存在是为了保持与原有代码的兼容性
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        Modbus_UART_RxCpltCallback(huart);
    }
    else if (huart->Instance == USART2)
    {
        usart2_rx_cnt++;

        if (usart2_rx_buf[usart2_rx_cnt - 1] == '\n' || usart2_rx_cnt >= RX_BUF_SIZE - 1)
        {
            usart2_rx_buf[usart2_rx_cnt] = '\0';
            rx_flag = 1;
            
            // 立即处理OneNet控制指令
            char *json_start = strchr((char *)usart2_rx_buf, '{');
            if (json_start != NULL)
            {
                JSON_Parse(json_start);
            }
            
            // 重置缓冲区，准备下一次接收
            usart2_rx_cnt = 0;
            memset(usart2_rx_buf, 0, RX_BUF_SIZE);
        }
        
        // 继续接收下一个字符
        HAL_UART_Receive_IT(g_huart2, &usart2_rx_buf[usart2_rx_cnt], 1);
    }
}

