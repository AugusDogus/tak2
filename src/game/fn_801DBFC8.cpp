#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
float ts_PopFloat(void* o, int ch);
}
struct V3 { F32 x, y, z; };
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) virtual void Apply(float* v, float f); };   // slot 56
// Passes a channel float and a channel vector (z first) to slot 56 of the entry.
extern "C" void Floater__MoveToPosSeconds(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    Blk* e = (Blk*)ts_PopActor(o, ch, 0);
    float f = ts_PopFloat(o, ch);
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    e->Apply(&v.x, f);
}
