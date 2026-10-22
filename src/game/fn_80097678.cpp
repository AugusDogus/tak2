#include "port/types.h"
struct Q { F32 x, y, z, w; Q(F32 a, F32 b, F32 c, F32 d) { x = a; y = b; z = c; w = d; } };
extern "C" F32* fn_802AB650(char*, int);
extern "C" void fn_802AB5A4(char*, int, float);
extern "C" void fn_80097678(char* p, int i) { F32* v = fn_802AB650(p, i); Q a(v[0], v[1], v[2], v[3]); Q* q = &a; Q b = *q; fn_802AB5A4(p, i, q->x); fn_802AB5A4(p, i, q->y); fn_802AB5A4(p, i, q->z); fn_802AB5A4(p, i, q->w); }
