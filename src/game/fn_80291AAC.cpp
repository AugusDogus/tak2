#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; U32 fl; char a[8]; V p10; V p1c; char b[0x3c]; V p64; char c[0x20]; F32 f90; char d[0x10]; S32 ia4; char e[0xc]; GP(void) o; GFN(void, cb, (void*, unsigned)); GP(void) arg; char g[8]; };
extern "C" { extern GP(Ent) lbl_803D62C0[]; }
extern "C" int fn_80291AAC(unsigned h, S32* p)
{
    Ent* e = &lbl_803D62C0[0][h >> 16];
    int v = *p;
    if (e->id != h) return 0;
    e->ia4 = v;
    return 1;
}
