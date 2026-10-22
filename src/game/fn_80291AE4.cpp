#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; U32 fl; char a[8]; V p10; V p1c; char b[0x3c]; V p64; char c[0x20]; F32 f90; char d[0x10]; S32 ia4; char e[0xc]; GP(void) o; GFN(void, cb, (void*, unsigned)); GP(void) arg; char g[8]; };
extern "C" { extern GP(Ent) lbl_803D62C0[]; }
extern "C" void fn_80291B40(Ent* e);
extern "C" int fn_80291AE4(unsigned h, void* cb)
{
    Ent* e = &lbl_803D62C0[0][h >> 16];
    if (e->id != h) return 0;
    if (!cb) e->cb = (void (*)(void*, unsigned))0;
    fn_80291B40(e);
    return 1;
}
