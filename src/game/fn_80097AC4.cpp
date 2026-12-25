#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_802AB5A4(char*, int, float);
extern "C" void fn_80097AC4(char* p, int i) { float r = fn_802AB6B8(p, i); float v = fn_802AB6B8(p, i); float d = __builtin_fabsf(r * lbl_803D5278[0]); if (!(v <= 0.0f)) { v -= d; if (!(v >= 0.0f)) v = 0.0f; } else if (!(v >= 0.0f)) { v += d; if (!(v <= 0.0f)) v = 0.0f; } fn_802AB5A4(p, i, v); }
// ppcdiff-run: PPC_RETF=fn_802AB6B8=0.0
// ppcdiff-run: PPC_RETF=fn_802AB6B8=5.0
// ppcdiff-run: PPC_RETF=fn_802AB6B8=-5.0
