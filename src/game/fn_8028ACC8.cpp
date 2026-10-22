#include "port/types.h"
#include "game/vtab.h"
struct G { char d[0x48]; F32 f; S32 flag; };
extern "C" { extern G lbl_803D6224; }
extern "C" void fn_8028ACC8(float f)
{
    G* g = &lbl_803D6224;
    if (f == g->f) return;
    g->f = f;
    g->flag = 1;
}
