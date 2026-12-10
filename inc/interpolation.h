#ifndef INTERPOLATION_H
#define INTERPOLATION_H

extern float lerp_1d(float x_min, float x_max, float y_min, float y_max, float x);

extern float lerp_2d(float x_min, float x_max, float y_min, float y_max, float x0y0, float x1y0, float x0y1, float x1y1, float x, float y);


#endif