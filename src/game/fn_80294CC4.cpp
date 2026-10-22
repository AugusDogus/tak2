#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; U32 fl; char a[8]; GP(V) p; V v; char b[0xf0]; };
extern "C" { extern GP(Ent) lbl_803D66E4[]; }
extern "C" int fn_80294CC4(unsigned h, V* v)
{
    Ent* e = &lbl_803D66E4[0][h >> 16];
    if (e->id != h) return 0;
    e->v = *v;
    e->p = &e->v;
    return 1;
}
