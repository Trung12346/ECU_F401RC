#include <stdint.h>
#include "main.h"

const uint32_t HRDW_DEBOUNCE = 0x5U;
const float TIM1_FREQ = 21000000.0f;
const float TIM2_FREQ = 42000000.0f;
const float TIM3_FREQ = 20000.0f;
const float TIM4_FREQ = 500000.0f;
const float TIM5_FREQ = 500000.0f;
const float TIM10_FREQ = 20000.0f;

const bool pfm_mode = false; //default to pwm if cleared
const float TIM10_T_ON = 0.012f; //safe operating on-duration for fuel pump for PFM mode
const float FP_PWM_FREQ = 250.0f; //frequency of fuel pump in PWM mode
const float FRP_HARD_FLOOR_CLAMP = 420.0f; //force shutdown fuel pump if pressure reaches a dangerous threshold

const float FI_PWM_FREQ = 100.0f;

const float predicted_RPM_weight_factor = 0.5;