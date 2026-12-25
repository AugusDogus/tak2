#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopInt(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
struct Obj { char d[0x14]; VS3(a) virtual float Eval(Vec3f p); };   // slot 3
// Evaluates the object in the channel at a point read from the channel (z first) and pushes the result.
extern "C" void Floater__GetNearestPathDistance(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    Obj* ob = (Obj*)ts_PopInt(o, ch);
    ts_PushFloat(o, ch, ob->Eval(v));
}
