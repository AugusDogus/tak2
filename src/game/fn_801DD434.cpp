#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushInt(void* o, int ch, int v);
}
struct V3 { F32 x, y, z; };
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) virtual int Test(float* v, float f); };   // slot 64
// Sets the channel to the result of slot 64 of the owner's block for a float and a vector (z first) read from the channel.
extern "C" void Mover__CheckObstacleVector(char* o, int ch)
{
    float f = ts_PopFloat(o, ch);
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    Blk* g = PORT_F(Blk*, o, 0xc8);
    if (g->Test(&v.x, f)) ts_PushInt(o, ch, 1);
    else ts_PushInt(o, ch, 0);
}
