#include "port/types.h"
struct Q { F32 x, y, z, w; Q(F32 a, F32 b, F32 c, F32 d) { x = a; y = b; z = c; w = d; } };
extern "C" F32* ts_PopInt(char*, int);
extern "C" void ts_PushFloat(char*, int, float);
static inline void Inline1(Q* q, char* p, int i) { Q b = *q; ts_PushFloat(p, i, q->x); }
extern "C" void Light__GetPointLightColorRGBA(char* p, int i) { F32* v = ts_PopInt(p, i); Q a(v[0], v[1], v[2], v[3]); Q* q = &a; Inline1(q, p, i); ts_PushFloat(p, i, q->y); ts_PushFloat(p, i, q->z); ts_PushFloat(p, i, q->w); }
