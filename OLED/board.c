#include "board.h"

void delay_us(uint32_t _us)
{
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;

    ticks = _us * (SystemCoreClock / 1000000);

    told = SysTick->VAL;

    while (1)
    {
        tnow = SysTick->VAL;

        if (tnow != told)
        {
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += SysTick->LOAD - tnow + told;

            told = tnow;

            if (tcnt >= ticks)
                break;
        }
    }
}

void delay_ms(uint32_t _ms) { HAL_Delay(_ms); }

void delay_1ms(uint32_t ms) { HAL_Delay(ms); }

void delay_1us(uint32_t us) { delay_us(us); }

