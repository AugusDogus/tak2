#include "port/types.h"
extern "C" F32 lbl_8036002C[];
extern "C" int Avatar__AreInputAxesNearZero(float a, float b) { float k = lbl_8036002C[0]; return __builtin_fabsf(a) < k && __builtin_fabsf(b) < k; }
