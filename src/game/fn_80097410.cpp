#include "port/types.h"
struct Q { F32 x, y, z, w; Q(F32 a, F32 b, F32 c, F32 d) { x = a; y = b; z = c; w = d; } Q Set(F32 a, F32 b, F32 c, F32 d) { x = a; y = b; z = c; w = d; return *this; } Q operator=(const Q& o) { return Set(o.x, o.y, o.z, o.w); } };
extern "C" float fn_802AB6B8(char*, int);
extern "C" Q* fn_802AB650(char*, int);
extern "C" void fn_80097410(char* p, int i) { float a = fn_802AB6B8(p, i); float b = fn_802AB6B8(p, i); float c = fn_802AB6B8(p, i); Q* d = fn_802AB650(p, i); Q t(a, b, c, 1.0f); *d = t; }
