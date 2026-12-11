#include <stdint.h>
#include "stm32f401xc.h"
#include "sys_cfg.h"
#include "engine_cfg.h"


void ignition_spkplg_set(float adv_angle, uint32_t crank_tmstp, float RPM)
{
	float T = 1.0f / (RPM / 60.0f);
	float equation_const = T * TIM2_FREQ;
	TIM2->CCR1 = crank_tmstp + (ENGIN_CFG.CRK_SENSOR_OFST - adv_angle) / 360.0f * equation_const;
	TIM2->CCR2 = crank_tmstp + (ENGIN_CFG.CRK_SENSOR_OFST - adv_angle + ENGIN_CFG.CYL_OFST) / 360.f * equation_const;
}

void ignition_spkplg_disable()
{
	TIM2->CCER &= ~(uint32_t)
	(
		TIM_CCER_CC1E |
		TIM_CCER_CC2E
	);
}

void ignition_spkplg_enable()
{
	TIM2->CCER |= (uint32_t)
	(
		TIM_CCER_CC1E |
		TIM_CCER_CC2E
	);
}