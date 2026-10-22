#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
struct V3 { F32 x, y, z; };
// Sets the entry's target point (+0x3dc) from a channel vector (x first) and marks it set (+0x3d8).
extern "C" void fn_801DA528(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    char* e = fn_801D5FBC(o, ch, 0);
    v.x = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    pv->z = fn_802AB6B8(o, ch);
    PORT_F(V3, e, 0x3dc) = v;
    PORT_F(S32, e, 0x3d8) = 1;
}
