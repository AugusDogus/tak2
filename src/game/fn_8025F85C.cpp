#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { int fn_8025E3EC(void* e, int j); int fn_8025E3E0(void* e); void fn_80262B6C(int x); }
struct Ring { GP(GP(void)) a; S32 n; };
struct O { GP(Ring) r; };
extern "C" void fn_8025F85C(O* o) {
    int i = 0;
    while (i < o->r->n) {
        int k = i; int ni = i + 1;
        Ring* r = o->r; int m = r->n;
        while (k < 0) k += m;
        GP(void)* a = r->a;
        while (k >= m) k -= m;
        void* e = a[k];
        for (int j = 0; j < fn_8025E3E0(e); j++) {
            int x = fn_8025E3EC(e, j);
            if (x) fn_80262B6C(x);
        }
        i = ni;
    }
}
