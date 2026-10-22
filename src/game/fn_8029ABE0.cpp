#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[4]; U32 id; char b[0x3a0]; };
extern "C" { extern GP(Ent) lbl_803D6A08[]; }
extern "C" Ent* fn_8029ABE0(unsigned h)
{
    Ent* e = &lbl_803D6A08[0][h >> 16];
    if (e->id != h) return 0;
    return e;
}
