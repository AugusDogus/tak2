#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" float ts_PopFloat(char*, int);
extern "C" void ts_PushFloat(char*, int, float);
extern "C" void MoveToValue(char* p, int i) { float r = ts_PopFloat(p, i); float k = ts_PopFloat(p, i); float v = ts_PopFloat(p, i); float d = __builtin_fabsf(r * lbl_803D5278[0]); if (!(v <= k)) { v -= d; if (!(v >= k)) v = k; } else if (!(v >= k)) { v += d; if (!(v <= k)) v = k; } ts_PushFloat(p, i, v); }
