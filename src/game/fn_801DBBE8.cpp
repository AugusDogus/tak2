#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_802AB650(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Obj { char d[0x14]; VS3(a) virtual float Eval(Vec3f p); };   // slot 3
// Evaluates the object in the channel at a point read from the channel (z first) and pushes the result.
extern "C" void fn_801DBBE8(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    Obj* ob = (Obj*)fn_802AB650(o, ch);
    fn_802AB5A4(o, ch, ob->Eval(v));
}
