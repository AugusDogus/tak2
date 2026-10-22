#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x108]; };
extern "C" { extern GP(Ent) lbl_803D66E4[]; }
extern "C" int fn_802936D0(unsigned h)
{
    Ent* e = &lbl_803D66E4[0][h >> 16];
    if (e->id != h) return 0;
    return (e->fl >> 6) & 1;
}
