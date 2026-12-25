// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; U32 fl; char a[8]; GP(V) p; char b[0xfc]; };
extern "C" { extern GP(Ent) lbl_803D66E4[]; extern V lbl_803D613C; }
extern "C" V fn_80294D1C(unsigned h)
{
    Ent* e = &lbl_803D66E4[0][h >> 16];
    if (e->id != h) return lbl_803D613C;
    return *e->p;
}
