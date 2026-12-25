// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
extern "C" F32 lbl_80365DBC[];
extern "C" F32 lbl_80365DC0[];
extern "C" F32 lbl_80365DC4[];
extern "C" const F32 lbl_80406F88;
extern "C" const F32 lbl_80406F68;
extern "C" const F32 lbl_80406F6C;
extern "C" const F32 lbl_80406F8C;
extern "C" void fn_80177D30(char*, int);
extern "C" void fn_80177E74(char* p, int i, float t) { int t1 = 0x14; float d = (t - ((F32*)(p + t1))[i]) * lbl_80406F88; if (d > lbl_80365DBC[0] || !(d >= lbl_80365DC0[0])) d = lbl_80365DC4[0]; while (d < -lbl_80406F68) d += lbl_80406F6C; while (d > lbl_80406F68) d -= lbl_80406F6C; ((F32*)(p + t1))[i] += d * lbl_80406F8C; fn_80177D30(p, i); }
