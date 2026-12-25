#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; U32 fl; char a[8]; V p10; char b[0xac]; };
extern "C" { extern GP(Ent) lbl_803D62C0[]; extern V lbl_803D613C; }
extern "C" V fn_80291928(unsigned h)
{
    Ent* e = &lbl_803D62C0[0][h >> 16];
    if (e->id != h) return lbl_803D613C;
    return e->p10;
}
