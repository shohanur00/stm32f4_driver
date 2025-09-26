#include "delay.h"


#ifdef DWT_DELAY

void Delay_Init(void)
{
    // 1. DEMCR - Debug Exception and Monitor Control Register
    //    VC_CORRESET = Bit 0 ? Halt on Reset enable
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk ;

    // 2. Reset the cycle counter
    DWT->CYCCNT = 0;

    // 3. Enable the cycle counter
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    // 4. Enable debug (C_DEBUGEN) in DHCSR
    CoreDebug->DHCSR |= CoreDebug_DHCSR_C_DEBUGEN_Msk;
}

void Delay_us(uint32_t us)
{
    uint32_t cycles_per_us = SystemCoreClock / 1000000U;
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * cycles_per_us;

    while ((DWT->CYCCNT - start) < ticks);
}


void Delay_ms(uint32_t ms)
{
    while(ms--)
    {
        Delay_us(1000);
    }
}


#endif
