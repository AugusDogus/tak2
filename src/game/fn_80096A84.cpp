#include "port/types.h"
extern "C" F32 lbl_80358670[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" float ts_PopFloat(char*, int);
extern "C" int Sfx_Play2D(char*, float, S32*, float);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void Sound__Play2DSfxLoop(char* p, int i) { S32 own; char* h = ts_PopString(p, i, &own); float f = ts_PopFloat(p, i); S32 r = 0; Sfx_Play2D(h, f, &r, lbl_80358670[0]); ts_PushInt(p, i, r); if (own && h) delete[] h; }
