#include "port/types.h"
#include "game/vtab.h"
struct Q { U16 n; };
struct Obj { char a[0x2d0]; S32 v2d0; GP(Q) v2d4; };
struct R { char a[0x88]; S32 v88; };
extern "C" {
Obj* fn_8029ABE0(unsigned h);
int fn_80281FE4(int a, int b);
R* fn_80275B34(Q* q, int i);
}
extern "C" int fn_8029ADF4(int self, unsigned h)
{
    Obj* o = fn_8029ABE0(h);
    if (!o) return 0;
    int p = o->v2d0;
    if (!p) return 0;
    int r = fn_80281FE4(p, self);
    if (r) return r;
    Q* q = o->v2d4;
    if (q) {
        int i = 0;
        if (i < q->n) {
            do {
                r = fn_80281FE4(fn_80275B34(q, i)->v88, self);
                if (r) return r;
                q = o->v2d4;
                i++;
            } while (i < q->n);
        }
    }
    return 0;
}
