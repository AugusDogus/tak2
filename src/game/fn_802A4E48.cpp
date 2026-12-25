// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
struct V { F32 x, y, z; V() {} };
struct Ent { U32 id; char a[0x34]; S32 n; S32 v3c; char b[0x4c]; };
extern "C" {
extern GP(Ent) lbl_803D7090[];
void fn_802A3DD8(Ent* e, float k, V* seg);
}
extern "C" void fn_802A4E48(unsigned h, int idx, V* a, V* b)
{
    Ent* e = &lbl_803D7090[0][h >> 16];
    if (e->id != h) return;
    if (idx >= e->n) return;
    e->v3c = idx - 1;
    V seg[2];
    seg[0] = *a;
    seg[1] = *b;
    fn_802A3DD8(e, 0.0f, seg);
    e->v3c = 0;
}
