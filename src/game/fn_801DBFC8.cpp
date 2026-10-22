#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_802AB6B8(void* o, int ch);
}
struct V3 { F32 x, y, z; };
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) virtual void Apply(float* v, float f); };   // slot 56
// Passes a channel float and a channel vector (z first) to slot 56 of the entry.
extern "C" void fn_801DBFC8(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    Blk* e = (Blk*)fn_801D5FBC(o, ch, 0);
    float f = fn_802AB6B8(o, ch);
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    e->Apply(&v.x, f);
}
