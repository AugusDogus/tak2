#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" float ts_PopFloat(char*, int);
extern "C" void ts_PushFloat(char*, int, float);
extern "C" void MoveToZero(char* p, int i) { float r = ts_PopFloat(p, i); float v = ts_PopFloat(p, i); float d = __builtin_fabsf(r * lbl_803D5278[0]); if (!(v <= 0.0f)) { v -= d; if (!(v >= 0.0f)) v = 0.0f; } else if (!(v >= 0.0f)) { v += d; if (!(v <= 0.0f)) v = 0.0f; } ts_PushFloat(p, i, v); }
