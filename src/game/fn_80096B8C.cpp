#include "port/types.h"
extern "C" F32 lbl_80358678[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" float ts_PopFloat(char*, int);
extern "C" int ts_PopInt(char*, int);
extern "C" int fn_801C0D14(int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" int Sfx_Play3D(char*, char*, float, float, S32*);
extern "C" void Sound__Play3DSfxExclusive(char* p, int i) { char* c = PORT_F(GP(char), p, 0xc8); S32 own; char* h = ts_PopString(p, i, &own); float t = ts_PopFloat(p, i); int k = ts_PopInt(p, i); int z = fn_801C0D14(k); if (z) ts_PushInt(p, i, k); else { S32 r = z; Sfx_Play3D(h, c, t, lbl_80358678[0], &r); ts_PushInt(p, i, r); } if (own && h) delete[] h; }
