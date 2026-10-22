#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x18]; U32 id; U8 b; char c[0x77]; };
extern "C" { extern GP(Ent) lbl_803D6F88[]; }
extern "C" int fn_8029F8BC(unsigned h, int v)
{
    Ent* e = &lbl_803D6F88[0][h >> 16];
    if (e->id != h) return 0;
    e->b = v;
    return 1;
}
