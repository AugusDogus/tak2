#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
float CPath_GetLength(char* h);
void ts_PushFloat(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS1(a) virtual Vec3f Get(float t); };   // slot 1
// Pushes the vector the owner's handle (+0x410) returns for (channel float * its scale).
extern "C" void Floater__GetPathPointFromT(char* o, int ch)
{
    float f = ts_PopFloat(o, ch);
    Hd* h = PORT_F(Hd*, PORT_F(char*, o, 0xc8), 0x410);
    Vec3f v = h->Get(f * CPath_GetLength((char*)h));
    Vec3f* pv = &v;
    ts_PushFloat(o, ch, v.x);
    ts_PushFloat(o, ch, pv->y);
    ts_PushFloat(o, ch, pv->z);
}
