#include "port/types.h"
struct M { F32 m[12]; };
extern "C" int fn_800E6724(char* p, int x, F32* v) { M* m = (M*)(p + 0x40); float a = v[0], b = v[1], c = v[2]; F32 r[3]; r[1] = a * m->m[3] + b * m->m[4] + c * m->m[5]; r[2] = a * m->m[6] + b * m->m[7] + c * m->m[8]; r[0] = a * m->m[0] + b * m->m[1] + c * m->m[2]; if (r[1] > PORT_F(F32, p, 0x470)) return PORT_F(S32, p, 0x428); return PORT_F(S32, p, 0x424); }
