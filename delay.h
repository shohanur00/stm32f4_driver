#ifndef DELAY_H
#define DELAY_H

#include "stm32f4xx.h"   // or your specific device header

// ----------------------
// Select delay backend
// ----------------------

//#define SYSTICK_DELAY
//#define TIMER_DELAY
#define DWT_DELAY   // optional high-precision backend

// ----------------------
// API Prototypes
// ----------------------
void Delay_Init(void);
void Delay_ms(uint32_t ms);
void Delay_us(uint32_t us);

#endif

