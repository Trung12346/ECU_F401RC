#include "interpolation.h"
#include "stdint.h"
#include "engine_cfg.h"
#include "3d_table_lookup.h"


float threed_tbl_look_up(float **tbl, float *rlkup, float *clkup, uint8_t max_rid, uint8_t max_cid, uint8_t *ltst_rid, uint8_t *ltst_cid, float x, float y)
{
	float x_min = 0;
	float x_max = 0;
	float y_min = 0;
	float y_max = 0;

	float x0y0 = 0;
	float x1y0 = 0;
	float x0y1 = 0;
	float x1y1 = 0;

	uint8_t ltst_rid_nset = 1;
	uint8_t ltst_cid_nset = 1;
	
	if (*(clkup + *ltst_cid) < x)
	{
		for (uint8_t i = *ltst_cid; i <= max_cid; i++)
		{
			if (*(clkup + i) >= x)
			{
				x_min = *(clkup + i - 1);
				x_max = *(clkup + i);
				*ltst_cid = i - 1;
				ltst_cid_nset = 0;
				
				break;
			}
		}
		if (ltst_cid_nset)
		{
			x_min = *(clkup + (max_cid - 1));
			x_max = *(clkup + max_cid);
		}
	} else if (*(clkup + *ltst_cid) > x)
	{
		for (uint8_t i = *ltst_cid; i >= 0; i--)
		{
			if (*(clkup + i) <= x)
			{
				x_min = *(clkup + i);
				x_max = *(clkup + i + 1);
				*ltst_cid = i;
				ltst_cid_nset = 0;
				
				break;
			}
		}
		if (ltst_cid_nset)
		{
			x_min = *(clkup);
			x_max = *(clkup + 1);
		}
	} else
	{
		if (*ltst_cid == max_cid)
		{
			x_min = *(clkup + max_cid - 1);
			x_max = *(clkup + max_cid);
		} else
		{
			x_min = *(clkup + *ltst_cid);
			x_max = *(clkup + *ltst_cid + 1);
		}
	}

	if (*(rlkup + *ltst_rid) < y)
	{
		for (uint8_t i = *ltst_rid; i <= max_cid; i++)
		{
			if (*(rlkup + i) >= y)
			{
				y_min = *(rlkup + i - 1);
				y_max = *(rlkup + i);
				*ltst_rid = i - 1;
				ltst_rid_nset = 0;
				
				break;
			}
		}
		if (ltst_rid_nset)
		{
			y_min = *(rlkup + (max_cid - 1));
			y_max = *(rlkup + max_cid);
		}
	} else if (*(rlkup + *ltst_rid) > y)
	{
		for (uint8_t i = *ltst_rid; i >= 0; i--)
		{
			if (*(rlkup + i) <= y)
			{
				y_min = *(rlkup + i);
				y_max = *(rlkup + i + 1);
				*ltst_rid = i;
				ltst_rid_nset = 0;
				
				break;
			}
		}
		if (ltst_rid_nset)
		{
			y_min = *(rlkup);
			y_max = *(rlkup + 1);
		}
	} else
	{
		if (*ltst_rid == max_cid)
		{
			y_min = *(rlkup + max_cid - 1);
			y_max = *(rlkup + max_cid);
		} else
		{
			y_min = *(rlkup + *ltst_rid);
			y_max = *(rlkup + *ltst_rid + 1);
		}
	}
	
	x0y0 = *(*(tbl + *ltst_rid) + *ltst_cid);
	x1y0 = *(*(tbl + *ltst_rid) + *ltst_cid + 1);
	x0y1 = *(*(tbl + *ltst_rid + 1) + *ltst_cid);
	x1y1 = *(*(tbl + *ltst_rid + 1) + *ltst_cid + 1);
	
	if (x < x_min) x = x_min;
	else if (x > x_max) x = x_max;
	if (y < y_min) y = y_min;
	else if (y > y_max) y = y_max;
	
	return lerp_2d(x_min, x_max, y_min, y_max, x0y0, x1y0, x0y1, x1y1, x, y);
}

float VE_cal(LkUpHis_t *his, LkUpRef_t ref)
{
	return threed_tbl_look_up((float **)ENGIN_CFG.VE_MAP, (float *)ENGIN_CFG.MAP_RLKUP, (float *)ENGIN_CFG.MAP_CLKUP, 14U, 18U, &his->ltst_rid, &his->ltst_cid, ref.x, ref.y);
}

float AFR_cal(LkUpHis_t *his, LkUpRef_t ref)
{
	return ENGIN_CFG.AFR_CONV * threed_tbl_look_up((float **)ENGIN_CFG.AFR_MAP, (float *)ENGIN_CFG.MAP_RLKUP, (float *)ENGIN_CFG.MAP_CLKUP, 14U, 18U, &his->ltst_rid, &his->ltst_cid, ref.x, ref.y);
}