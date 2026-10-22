#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x28]; S32 v28; S32 v2c; };
extern "C" { extern S lbl_803D6F84; }
extern "C" void fn_8029F2C0(int v)
{
    S* s = &lbl_803D6F84;
    if (v != s->v28) return;
    int z = 0;
    s->v28 = z;
    s->v2c = z;
}
