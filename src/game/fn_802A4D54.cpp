#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; char a[4]; U16 fl; char b[0x76]; S32 v80; char c[8]; };
extern "C" { extern GP(Ent) lbl_803D7090[]; }
extern "C" int fn_802A4D54(unsigned h)
{
    Ent* e = &lbl_803D7090[0][h >> 16];
    if (e->id != h) return 0;
    if (e->fl & 4) return 1;
    return 0;
}
