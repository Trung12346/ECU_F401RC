#ifndef TIM_H
#define TIM_H

#include "main.h"
#include "stm32f401xc.h"

extern void tim_init(void);
	
extern void tim_en(void);

STATIC_INLINE void tim5_oc1en(void)
{
	TIM5->CCER |= (uint32_t)TIM_CCER_CC1E;
}

#endif