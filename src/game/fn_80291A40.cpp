#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; U32 fl; char a[8]; V p10; V p1c; char b[0x3c]; V p64; char c[0x20]; F32 f90; char d[0x10]; S32 ia4; char e[0xc]; GP(void) o; GFN(void, cb, (void*, unsigned)); GP(void) arg; char g[8]; };
extern "C" { extern GP(Ent) lbl_803D62C0[]; }
extern "C" int fn_80291A40(unsigned h, V* v)
{
    Ent* e = &lbl_803D62C0[0][h >> 16];
    if (e->id != h) return 0;
    if (e->fl & 4) return 0;
    e->p64 = *v;
    e->fl = e->fl | 0x100000;
    return 1;
}
