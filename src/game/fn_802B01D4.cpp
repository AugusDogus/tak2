#include "port/types.h"
#include "game/vtab.h"
struct O { char a[4]; S16 h4; };
extern "C" { extern F32 lbl_803843F4[]; }
extern "C" void fn_802B01D4(O* o, float f)
{
    o->h4 = (int)(f * lbl_803843F4[0]);
}
