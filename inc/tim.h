#ifndef TIM_H
#define TIM_H

#include "main.h"
#include "stm32f401xc.h"
#include "sys_cfg.h"

extern void tim_init(void);
	
extern void tim_en(void);

STATIC_INLINE void tim5_oc1en(void)
{
	TIM5->CCER |= (uint32_t)TIM_CCER_CC1E;
}

STATIC_INLINE void tim10_mode_pfm(void)
{
	TIM10->CCR1 = (uint32_t)(TIM10_T_ON * TIM10_FREQ);
}

STATIC_INLINE void tim10_mode_pwm(void)
{
	TIM10->ARR = (uint32_t)0x28U; //500Hz
}
STATIC_INLINE void tim2_cc3_cis(void)
{
	TIM2->SR = ~TIM_SR_CC3IF;
}
STATIC_INLINE void tim2_cc4_cis(void)
{
	TIM2->SR = ~TIM_SR_CC4IF;
}
#endif