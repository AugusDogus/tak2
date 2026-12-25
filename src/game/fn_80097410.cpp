#include "port/types.h"
struct Q { F32 x, y, z, w; Q(F32 a, F32 b, F32 c, F32 d) { x = a; y = b; z = c; w = d; } Q Set(F32 a, F32 b, F32 c, F32 d) { x = a; y = b; z = c; w = d; return *this; } Q operator=(const Q& o) { return Set(o.x, o.y, o.z, o.w); } };
extern "C" float ts_PopFloat(char*, int);
extern "C" Q* ts_PopInt(char*, int);
extern "C" void Light__SetPointLightColor(char* p, int i) { float a = ts_PopFloat(p, i); float b = ts_PopFloat(p, i); float c = ts_PopFloat(p, i); Q* d = ts_PopInt(p, i); Q t(a, b, c, 1.0f); *d = t; }
