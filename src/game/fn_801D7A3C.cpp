#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
int fn_80294CC4(int n, F32* v);
}
struct V3 { F32 x, y, z; };
// Reads a count and three float arguments of the channel and passes them to fn_80294CC4.
extern "C" int fn_801D7A3C(char* o, int ch)
{
    int n = fn_802AB650(o, ch);
    float x = fn_802AB6B8(o, ch);
    float y = fn_802AB6B8(o, ch);
    float z = fn_802AB6B8(o, ch);
    V3 v;
    V3* pv = &v;
    v.x = x;
    pv->y = y;
    pv->z = z;
    return fn_80294CC4(n, &v.x);
}
