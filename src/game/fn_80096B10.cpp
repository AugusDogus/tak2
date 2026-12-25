#include "port/types.h"
extern "C" F32 lbl_80358674[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" float ts_PopFloat(char*, int);
extern "C" int Sfx_Play3D(char*, char*, float, float, int);
extern "C" void Sound__Play3DSfx(char* p, int i) { char* o = PORT_F(GP(char), p, 0xc8); S32 own; char* h = ts_PopString(p, i, &own); Sfx_Play3D(h, o, ts_PopFloat(p, i), lbl_80358674[0], 0); if (own && h) delete[] h; }
