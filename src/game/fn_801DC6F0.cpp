#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopInt(void* o, int ch);
void fn_8026DCDC(char* h, float f);
void ts_PushFloat(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS1(a) virtual Vec3f Get(); };   // slot 1
// Applies the channel float to the handle in the channel, then pushes the vector it returns.
extern "C" void Floater__GetPathPointFromDistance(char* o, int ch)
{
    float f = ts_PopFloat(o, ch);
    Hd* h = (Hd*)ts_PopInt(o, ch);
    fn_8026DCDC((char*)h, f);
    Vec3f v = h->Get();
    Vec3f* pv = &v;
    ts_PushFloat(o, ch, v.x);
    ts_PushFloat(o, ch, pv->y);
    ts_PushFloat(o, ch, pv->z);
}
