#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_802AB5A4(char*, int, float);
extern "C" void fn_80097A0C(char* p, int i) { float r = fn_802AB6B8(p, i); float k = fn_802AB6B8(p, i); float v = fn_802AB6B8(p, i); float d = __builtin_fabsf(r * lbl_803D5278[0]); if (!(v <= k)) { v -= d; if (!(v >= k)) v = k; } else if (!(v >= k)) { v += d; if (!(v <= k)) v = k; } fn_802AB5A4(p, i, v); }
