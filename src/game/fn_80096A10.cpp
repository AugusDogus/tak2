#include "port/types.h"
extern "C" F32 lbl_8035866C[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" float ts_PopFloat(char*, int);
extern "C" int Sfx_Play2D(char*, float, int, float);
extern "C" void Sound__Play2DSfx(char* p, int i) { S32 own; char* h = ts_PopString(p, i, &own); Sfx_Play2D(h, ts_PopFloat(p, i), 0, lbl_8035866C[0]); if (own && h) delete[] h; }
