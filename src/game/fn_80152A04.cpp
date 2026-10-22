#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80364114[];
extern "C" float fn_80152A04(char* p, float a, float b, float c, float d) { float s = c + d; float r = a * c + b * d; if (!IsZero(s, r)) return r / s; return lbl_80364114[0]; }
