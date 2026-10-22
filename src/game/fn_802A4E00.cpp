#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; char a[4]; U16 fl; char b[0x76]; S32 v80; char c[8]; };
extern "C" { extern GP(Ent) lbl_803D7090[]; }
extern "C" void fn_802A4E00(unsigned h, int on)
{
    Ent* e = &lbl_803D7090[0][h >> 16];
    if (e->id != h) return;
    if (on) e->fl = e->fl | 0x800;
    else e->fl = e->fl & ~0x800;
}
