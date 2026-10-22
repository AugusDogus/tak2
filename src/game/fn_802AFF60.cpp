#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_803843B0[]; }
extern "C" void fn_802AFF60(S16* p, int v)
{
    *p = (int)((float)v * lbl_803843B0[0]);
}
