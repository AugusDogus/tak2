#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[20]; U16 v; char b[2]; U32 id; char c[120]; };
extern "C" { extern GP(Ent) lbl_803D6F88[]; }
extern "C" int fn_8029F85C(unsigned h)
{
    Ent* e = &lbl_803D6F88[0][h >> 16];
    if (e->id != h) return 0;
    return e->v;
}
