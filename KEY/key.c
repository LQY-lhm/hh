#include "key.h"
#include "board.h"
#include "oled.h"
#include "oled_show.h"

static volatile uint8_t key_flag = 0;
static void (*key_callback)(void) = 0;

void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    GPIO_InitStruct.Pin = KEY_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(KEY_PORT, &GPIO_InitStruct);
    
    HAL_NVIC_SetPriority(EXTI0_IRQn, 1, 1);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

void KEY_SetCallback(void (*callback)(void))
{
    key_callback = callback;
}

uint8_t KEY_GetFlag(void)
{
    return key_flag;
}

void KEY_ClearFlag(void)
{
    key_flag = 0;
}

void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(KEY_PIN);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if(GPIO_Pin == KEY_PIN)
    {
        key_flag = 1;
        
        if(key_callback != 0)
        {
            key_callback();
        }
    }
}

