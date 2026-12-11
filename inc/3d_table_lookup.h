#ifndef TD_TABLE_LOOKUP_H
#define TD_TABLE_LOOKUP_H

#include <stdint.h>

typedef struct
{
	uint8_t ltst_rid;
	uint8_t ltst_cid;
} LkUpHis_t;

typedef struct
{
	float x;
	float y;
} LkUpRef_t;


extern float threed_tbl_look_up(float **tbl, float *rlkup, float *clkup, uint8_t max_rid, uint8_t max_cid, uint8_t *ltst_rid, uint8_t *ltst_cid, float x, float y);

extern float VE_cal(LkUpHis_t *his, LkUpRef_t ref);

extern float AFR_cal(LkUpHis_t *his, LkUpRef_t ref);

#endif