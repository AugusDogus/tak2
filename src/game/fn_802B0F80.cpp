#include "port/types.h"
#include "game/vtab.h"
struct E { U32 v0; S32 v4; S32 v8; char a[8]; S32 v14; char b[4]; };
struct P { U32 n; char a[8]; GP(E) e; };
extern "C" E* fn_802B0F80(P* p, int key, int flag)
{
    E* best = 0;
    unsigned bestv = 0xffffffff;
    unsigned i = 0;
    E* e = p->e;
    if (i < p->n) {
        unsigned n = p->n;
        do {
            if (e->v8 != 0 && e->v4 != key && e->v0 <= bestv) {
                S32* q = (S32*)e->v14;
                if (q) {
                    if (flag) {
                        if (q[2] & 0x1000) { bestv = e->v0; best = e; }
                    } else {
                        if (!(q[2] & 0x1000)) { bestv = e->v0; best = e; }
                    }
                } else {
                    if (!flag) { bestv = e->v0; best = e; }
                }
            }
            i++;
            e++;
        } while (i < n);
    }
    if (best) best->v4 = key;
    return best;
}
