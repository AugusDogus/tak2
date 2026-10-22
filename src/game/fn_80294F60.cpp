#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x104]; S32 i10c; };
extern "C" { extern GP(Ent) lbl_803D66E4[]; }
extern "C" int fn_80294F60(unsigned h, int v)
{
    Ent* e = &lbl_803D66E4[0][h >> 16];
    if (e->id != h) return 0;
    e->i10c = v;
    return 1;
}
