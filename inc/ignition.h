#ifndef IGNITION_H
#define IGNITION_H

#include <stdint.h>

extern void ignition_spkplg_set(float adv_angle, uint32_t crank_tmstp, float RPM);

extern void ignition_spkplg_disable();

extern void ignition_spkplg_enable();

#endif