#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the squared length of a channel vector.
extern "C" void fn_801E0DE0(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    v.x = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    pv->z = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, (v * v).Ref().Sum());
}
