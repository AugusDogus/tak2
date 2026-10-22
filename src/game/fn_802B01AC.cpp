#include "port/types.h"
#include "game/vtab.h"
struct O { char a[6]; S16 h6; };
extern "C" { extern F32 lbl_803843E4[]; }
extern "C" void fn_802B01AC(O* o, float f)
{
    o->h6 = (int)(f * lbl_803843E4[0]);
}
