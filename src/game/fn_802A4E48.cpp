// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; char a[0x34]; S32 n; S32 v3c; char b[0x4c]; };
extern "C" {
extern GP(Ent) lbl_803D7090[];
extern F32 lbl_8038413C[];
void fn_802A3DD8(Ent* e, V* a, V* b, float k);
}
extern "C" void fn_802A4E48(unsigned h, int idx, V* a, V* b)
{
    Ent* e = &lbl_803D7090[0][h >> 16];
    if (e->id != h) return;
    if (idx >= e->n) return;
    e->v3c = idx - 1;
    int c = 1;
    do {} while (c-- != 0);
    V va = *a;
    V vb = *b;
    fn_802A3DD8(e, &va, a, lbl_8038413C[0]);   // the original passes the caller's a, not the copy vb (r5 untouched); vb is a dead copy it keeps
    e->v3c = 0;
}
