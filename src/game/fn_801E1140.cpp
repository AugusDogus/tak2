#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
int fn_802AB650(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
char* fn_801D5FBC(void* a, int b, int c);
void fn_801BDB9C(void* a, int b, float v);
}
// Reads a channel vector, a float and an int and passes them on.
extern "C" void fn_801E1140(char* o, int ch)
{
    PORT_TEMP0(Vec3f, v);
    Vec3f* pv = &v;
    v.x = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    pv->z = fn_802AB6B8(o, ch);
    float f = fn_802AB6B8(o, ch);
    int n = fn_802AB650(o, ch);
    fn_801BDB9C(pv, n, f);
}
