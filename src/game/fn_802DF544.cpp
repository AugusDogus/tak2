#include "port/types.h"
#include "game/vtab.h"
struct B { char a[0xc4]; S32 vc4; F32 fc8, fcc; };
extern "C" void fn_802E14FC(void* o, float a, float b);
extern "C" int fn_802DF544(int u, void* o, B* b)
{
    if (b->vc4) fn_802E14FC(o, b->fc8, b->fcc);
    return 1;
}
