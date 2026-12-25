#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8037C9B4[];
float ts_PopFloat(void* o, int ch);
}
struct V3 { F32 x, y, z; };
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) virtual void Apply(float* v, float f); };   // slot 56
// Passes a channel vector (z first) and the default value to slot 56 of the owner's block.
extern "C" void Floater__MoveToPos(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    PORT_F(Blk*, o, 0xc8)->Apply(&v.x, lbl_8037C9B4[0]);
}
