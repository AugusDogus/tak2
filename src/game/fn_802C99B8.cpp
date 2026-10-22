#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x9c]; S32 v9c; char b[0x18]; S32 vb8; S32 vbc; };
extern "C" void fn_802C99B8(O* o, int a, int b, int c)
{
    o->v9c = c;
    if (a) o->vb8 = a;
    o->vbc = b;
}
