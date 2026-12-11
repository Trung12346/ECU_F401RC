#include "core.h"
#include "pio.h"
#include "dma.h"
#include "adc.h"
#include "tim.h"
#include "engine_cfg.h"
#include "phys_const.h"
#include "sys_cfg.h"
#include <stdint.h>
#include "stm32f401xc.h"
#include "average.h"
#include "pid.h"
#include "interpolation.h"
#include "fuel_pump.h"
#include "3d_table_lookup.h"
#include "fuel_injector.h"
#include "ignition.h"
#include "polynomial.h"

volatile uint16_t adc_scan[7];
volatile uint32_t crank_tmstp;
uint32_t prev_crank_tmstp = 0;
uint32_t crank_dt = 0;
const uint8_t ft_arr_size = 128;
const uint8_t st_arr_size = 16;
const uint8_t rpm_threshold = 100;
ALIGN_WORD uint16_t map_his[128];
ALIGN_WORD uint16_t frp_his[128];
ALIGN_WORD uint16_t iat_his[128];
ALIGN_WORD uint16_t tps_his[16];
ALIGN_WORD uint16_t ot_his[16];
ALIGN_WORD uint16_t et1_his[16];
ALIGN_WORD uint16_t et2_his[16];
ALIGN_WORD PIDModel_t pid_fp;
uint8_t ft_id = 0;
uint8_t st_id = 0;
uint16_t tps_default;
SystemState ss = SYSTEM_INIT;
ProgramDefinedState pds = PROGRAM_DEF_DEFAULT;
EngineModel_t engine;
PIDModel_t fp_pid = (PIDModel_t)
{
	.kp = 0.002f,
	.ki = 0.0003f,
	.kd = 0.0001f,
	.integral = 0.0f,
	.previous_error = 0.0f,
	.setpoint = 300.0f,
	.integral_max = 100.0f,
	.integral_min = -300.0f,
	.output = 0.0f
};
bool ft_rdy;
bool frp_rdy;
uint16_t loop_tmstp;
float dt; //firmware for(;;) loop delta time

uint16_t fp_suspend_tmstp;
bool fp_is_suspended = false;

uint16_t debug;

LkUpHis_t lkuphis = (LkUpHis_t){.ltst_cid = 0, .ltst_rid = 0};


//math vars
float MAF = 0.0f;
float n_vol = 0.0f;
float fw = 0.0f; //fuel weight in gram
float fwpi = 0.0f;
float fwpips = 0.0f;

float RPM_rbfr[256] = {0};
uint8_t rpm_id = 0;
float RPMps_rbfr[256] = {0};
uint8_t rpmps_id = 0;
float predicted_RPM = 0;

int main()
{
	//compile time constants
	const float precomp_MAF_equation_constant = (M_air * ENGIN_CFG.DISPMT) / R / 120;
	
	//configure hardware
	core_clock_init();
	pio_init();
	dma2_init((uintptr_t)adc_scan, (uintptr_t)&crank_tmstp);
	adc_init();
	tim_init();

	dma2_en();
	adc_en();
	tim_en();
	
	NVIC_EnableIRQ(DMA2_Stream0_IRQn);
	NVIC_EnableIRQ(DMA2_Stream4_IRQn);
	NVIC_EnableIRQ(TIM2_IRQn);
	NVIC_SetPriority(DMA2_Stream0_IRQn, 14);
	NVIC_SetPriority(DMA2_Stream4_IRQn, 0);
	NVIC_SetPriority(TIM2_IRQn, 0);
	
	
	//init software
	for(uint8_t i = 0; i < 16; i++)
	{
		adc_strt();
		stall(5000);
	}
	tps_default = (uint16_t)(avg_16(tps_his) + 15U); //error margin
	loop_tmstp = TIM1->CNT;
	
	tim5_oc1en();
	//main loop
	for(;;)
	{
		//process component parameters
		dt = (float) (TIM1->CNT - loop_tmstp) / TIM1_FREQ;
		
		//update engine model
		float map_v = avg_128(map_his);
		engine.MAP = lerp_1d(
			ENGIN_CFG.MAP_MIN_VOLTG,
			ENGIN_CFG.MAP_MAX_VOLTG,
			ENGIN_CFG.MAP_MIN_PRES,
			ENGIN_CFG.MAP_MAX_PRES,
			map_v
		);
		
		float frp_v = adc2v_3d247(avg_128(frp_his));
		engine.FRP = lerp_1d(
			ENGIN_CFG.FRP_MIN_VOLTG,
			ENGIN_CFG.FRP_MAX_VOLTG,
			ENGIN_CFG.FRP_MIN_PRES,
			ENGIN_CFG.FRP_MAX_PRES,
			frp_v
		);
		
		fp_pid.output = pid(
			&fp_pid,
			engine.FRP,
			dt
		);
		if (engine.FRP >= FRP_HARD_FLOOR_CLAMP)
		{
			TIM10->CCER &= ~(uint32_t)TIM_CCER_CC1E;
		} else
		{
			fuel_pmp_set_pwm(fp_pid.output);
		}
		
		//engine.TPS = avg_16(tps_his);
		float iat_v = adc2v_3d247(avg_16(iat_his));
		engine.IAT = polynomial_quintic(PQ_IAT_a, PQ_IAT_b, PQ_IAT_c, PQ_IAT_d, PQ_IAT_e, PQ_IAT_f, iat_v);
		//engine.ET1 = avg_16(et1_his);
		//engine.ET2 = avg_16(et2_his);
		//engine.OT = avg_16(ot_his);

		
		
		
		
		//update hardware
		//fuel_pmp_set_pfm(fp_pid.output);
		
		//fuel_pmp_set(0.4f);
		//---------------
		
		switch(ss)
		{
			case SYSTEM_INIT:
				if(ft_rdy && frp_rdy)
				{
					ss = SYSTEM_STB;
					fuel_injector_disable();
				}
				break;
			case SYSTEM_STB:
				if(engine.RPM >= rpm_threshold)
				{
					ss = SYSTEM_NORM_OPERATION;
					fuel_injector_enable();
				}
				break;
			case SYSTEM_NORM_OPERATION:
				if(engine.RPM == 0)
				{
					ss = SYSTEM_STB;
				}
				break;
			case SYSTEM_IGNITION_DISABLED:
				break;
			default:
				break;
		}
		switch(pds)
		{
			case PROGRAM_DEF_DEFAULT:
				break;
			case PROGRAM_DEF_CYCLIC_IDLE:
				break;
			case PROGRAM_DEF_REV_LIMIT:
				break;
			default:
				break;
		}
		
		if(engine.FRP >= 250.0f)
		{
			frp_rdy = true;
		}
		
		loop_tmstp = TIM1->CNT;
		
		//fuel injection
		n_vol = VE_cal(&lkuphis, (LkUpRef_t){.x = engine.RPM, .y = engine.MAP}) / 100.0f;
		
		// MAF = (M_air * ENGIN_CFG.DISPMT * n_vol * (engine.MAP - p_atm / ENGIN_CFG.CR)) / (R * engine.IAT) * (engine.RPM / 120.0f);
		MAF = (n_vol * (engine.MAP - p_atm / ENGIN_CFG.CR)) / engine.IAT * engine.RPM * precomp_MAF_equation_constant;
		
		fw = MAF / AFR_cal(&lkuphis, (LkUpRef_t){.x = engine.RPM, .y = engine.MAP});
		fwpi = fw / ENGIN_CFG.CYL_CNT;
		fwpips = fwpi / (1.0f / (engine.RPM / 30.0f));
		
		fuel_injector_set_pwm(fwpips / ENGIN_CFG.IJT_FR);
	}
}

void DMA2_Stream4_IRQHandler()
{
	if(DMA2->HISR & DMA_HISR_TCIF4)
	{
		//miracle happens here
		crank_dt = crank_tmstp - prev_crank_tmstp;
		RPM_rbfr[rpm_id] = 60.0f * TIM2_FREQ / crank_dt;
		RPMps_rbfr[rpmps_id] = (RPM_rbfr[rpm_id] - RPM_rbfr[(uint8_t)(rpm_id - 1U)]) / (float)crank_dt;
		
		predicted_RPM = RPM_rbfr[(uint8_t)(rpm_id - 1)] + RPMps_rbfr[(uint8_t)(rpmps_id - 1U)] * (float)crank_dt;
		
		engine.RPM = predicted_RPM * predicted_RPM_weight_factor + RPM_rbfr[rpm_id] * (1.0f - predicted_RPM_weight_factor);
		RPM_rbfr[rpm_id] = engine.RPM;
		
		//ignition
		ignition_spkplg_set
		(
			lerp_1d(ENGIN_CFG.IGT_MIN_RPM, ENGIN_CFG.IGT_MAX_RPM, ENGIN_CFG.IGT_MIN_OFST, ENGIN_CFG.IGT_MAX_OFST, engine.RPM),
			crank_tmstp,
			engine.RPM
		);
		
		rpm_id++;
		rpmps_id++;
		prev_crank_tmstp = crank_tmstp;
	}
	dma2_s4_cis();
}

void DMA2_Stream0_IRQHandler()
{
	if(DMA2->LISR & DMA_LISR_TCIF0)
	{
		map_his[ft_id] = adc_scan[1];
		frp_his[ft_id] = adc_scan[0];
		iat_his[ft_id] = adc_scan[2];
		tps_his[st_id] = adc_scan[3];
		et1_his[st_id] = adc_scan[4];
		et2_his[st_id] = adc_scan[5];
		ot_his[st_id] = adc_scan[6];
		
		if(++ft_id >= ft_arr_size) {ft_id = 0; ft_rdy = true;}
		if(++st_id >= st_arr_size) st_id = 0;
	}
	dma2_s0_cis();
}

/*
void TIM2_IRQHandler()
{
	if (TIM2->SR & TIM_SR_CC3IF)
	{
		
		
		tim2_cc3_cis();
	} else if (TIM2->SR & TIM_SR_CC4IF)
	{
		tim2_cc4_cis();
	}
}
*/