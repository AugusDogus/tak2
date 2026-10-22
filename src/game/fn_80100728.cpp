#include "port/types.h"
extern "C" const F32 lbl_8035F15C[];
extern "C" const F32 lbl_8035F160[];
struct V3 { F32 x, y, z; };
extern "C" void fn_80100728(char* p) { char* q = PORT_F(GP(char), p, 0x40c); if (!q) return; V3* v = (V3*)(p + 0x14); *v = *(V3*)(q + 0x34); v->z = v->z - lbl_8035F15C[0]; v->y = v->y + lbl_8035F160[0]; }
