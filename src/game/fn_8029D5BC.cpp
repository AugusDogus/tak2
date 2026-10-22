#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x90]; U32 h; S32 v; };
extern "C" { extern GP(Ent) lbl_803D6D1C[]; }
extern "C" void fn_8029D5BC(unsigned h, int v)
{
    Ent* e = &lbl_803D6D1C[0][h >> 16];
    if (e->h != h) return;
    e->v = v;
}
