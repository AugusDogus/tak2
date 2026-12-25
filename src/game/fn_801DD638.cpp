#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS5(h) virtual Vec3f Get(float t); };   // slot 61
// Pushes the vector slot 61 of the owner's block returns for the channel float.
extern "C" void Mover__GetJoystickWorldDir(char* o, int ch)
{
    Blk* g = PORT_F(Blk*, o, 0xc8);
    float f = ts_PopFloat(o, ch);
    Vec3f v = g->Get(f);
    Vec3f* pv = &v;
    ts_PushFloat(o, ch, v.x);
    ts_PushFloat(o, ch, pv->y);
    ts_PushFloat(o, ch, pv->z);
}
