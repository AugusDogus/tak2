#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
int Emitter__SetWorldPosition(int n, F32* v);
}
struct V3 { F32 x, y, z; };
// Reads a count and three float arguments of the channel and passes them to Emitter__SetWorldPosition.
extern "C" int Actor__SetParticleEmitterWorldPos(char* o, int ch)
{
    int n = ts_PopInt(o, ch);
    float x = ts_PopFloat(o, ch);
    float y = ts_PopFloat(o, ch);
    float z = ts_PopFloat(o, ch);
    V3 v;
    V3* pv = &v;
    v.x = x;
    pv->y = y;
    pv->z = z;
    return Emitter__SetWorldPosition(n, &v.x);
}
