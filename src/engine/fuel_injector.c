#include "stm32f401xc.h"

void fuel_injector_set_pwm(float dc)
{
	if (dc == 0)
	{
		TIM3->CCER &= ~(uint32_t)TIM_CCER_CC1E;
		TIM3->CCER &= ~(uint32_t)TIM_CCER_CC2E;
	}
	else
	{
		if (dc > 1) dc = 1;
		TIM3->CCER |= (uint32_t)TIM_CCER_CC1E;
		TIM3->CCER |= (uint32_t)TIM_CCER_CC2E;
		TIM3->CCR1 = (uint32_t)(dc * TIM3->ARR);
		TIM3->CCR2 = (uint32_t)(dc * TIM3->ARR);
	}
}

void fuel_injector_disable()
{
	TIM3->CCER &= ~(uint32_t)TIM_CCER_CC1E;
	TIM3->CCER &= ~(uint32_t)TIM_CCER_CC2E;
}

void fuel_injector_enable()
{
	TIM3->CCER |= (uint32_t)TIM_CCER_CC1E;
	TIM3->CCER |= (uint32_t)TIM_CCER_CC2E;
}