#include "port/types.h"
struct O { char pad[0x14]; S32 i14; S32 i18; char pad2[0x338 - 0x1c]; char sub[0x1c]; S32 v; S32 v2; };
extern "C" void Sphere__SetTexture(void*, int, int, int, int, int);
extern "C" float fn_802DBF10(O* o)
{
    Sphere__SetTexture(o->sub, o->i14, o->i18 + 1, 0, 1, 1);
    return (float)o->v2;
}
