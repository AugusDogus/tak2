#include "port/types.h"
extern "C" float sqrtf(float);
extern "C" F32 lbl_80360038[];
extern "C" float fn_80119E68(float x, float y) { float r = sqrtf(x * x + y * y); float k = lbl_80360038[0]; if (r > k) r = k; return r; }
