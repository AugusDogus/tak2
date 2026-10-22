// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_8029ABE0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct Q { U16 n; char a[2]; };
struct Obj { char a[0x2d0]; S32 v2d0; GP(Q) v2d4; S32 v2d8; S32 v2dc; char b[0x48]; S32 v328; };
struct R { char a[0xc]; F32 f0c; char b[0x7c]; S32 v8c; };
struct N { GP(N) next; S32 h; };
extern "C" {
extern GP(N) lbl_803D6A18[];
extern F32 lbl_80383E08[];
Obj* fn_8029ABE0(unsigned h);
R* fn_80275B34(Q* q, int i);
}
extern "C" int fn_8029ACC0(int a, Q* b, unsigned h)
{
    if (h) {
        Obj* o = fn_8029ABE0(h);
        if (!o) return 0;
        if (o->v328) return 1;
        o->v2d0 = a;
        o->v2d4 = b;
        if (b) {
            o->v2d8 = b->n;
            if (fn_80275B34(b, b->n - 1)->f0c == lbl_80383E08[0]) o->v2d8 = b->n - 1;
        }
        o->v2dc = 0;
        if (!b) return 1;
        for (int i = 0; i < o->v2d4->n; i++) {
            if (fn_80275B34(o->v2d4, i)->v8c != -1) { o->v2dc = 1; break; }
        }
        return 1;
    }
    int r = 1;
    N* n = lbl_803D6A18[0];
    if (n) do {
        if (!fn_8029ACC0(a, b, n->h)) r = 0;
        n = n->next;
    } while (n);
    return r;
}
