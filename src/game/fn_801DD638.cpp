#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS5(h) virtual Vec3f Get(float t); };   // slot 61
// Pushes the vector slot 61 of the owner's block returns for the channel float.
extern "C" void fn_801DD638(char* o, int ch)
{
    Blk* g = PORT_F(Blk*, o, 0xc8);
    float f = fn_802AB6B8(o, ch);
    Vec3f v = g->Get(f);
    Vec3f* pv = &v;
    fn_802AB5A4(o, ch, v.x);
    fn_802AB5A4(o, ch, pv->y);
    fn_802AB5A4(o, ch, pv->z);
}
