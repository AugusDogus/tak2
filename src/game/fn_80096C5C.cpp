#include "port/types.h"
extern "C" F32 lbl_8035867C[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" float ts_PopFloat(char*, int);
extern "C" int Sfx_Play3D(char*, char*, float, float, S32*);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void Sound__Play3DSfxLoop(char* p, int i) { char* o = PORT_F(GP(char), p, 0xc8); S32 own; char* h = ts_PopString(p, i, &own); float f = ts_PopFloat(p, i); S32 r = 0; Sfx_Play3D(h, o, f, lbl_8035867C[0], &r); ts_PushInt(p, i, r); if (own && h) delete[] h; }
