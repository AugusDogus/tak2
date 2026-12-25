#include "port/types.h"
struct O { S32 a, b, c, d; GP(char) vt; };
extern "C" { extern char EzNode__vtable[]; }
extern "C" O* EzNode__ctor(O* o)
{
    o->vt = EzNode__vtable;
    o->a = 0;
    o->b = 0;
    o->c = 0;
    o->d = 0;
    return o;
}
