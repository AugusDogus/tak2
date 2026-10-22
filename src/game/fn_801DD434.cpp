#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB564(void* o, int ch, int v);
}
struct V3 { F32 x, y, z; };
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) virtual int Test(float* v, float f); };   // slot 64
// Sets the channel to the result of slot 64 of the owner's block for a float and a vector (z first) read from the channel.
extern "C" void fn_801DD434(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    Blk* g = PORT_F(Blk*, o, 0xc8);
    if (g->Test(&v.x, f)) fn_802AB564(o, ch, 1);
    else fn_802AB564(o, ch, 0);
}
