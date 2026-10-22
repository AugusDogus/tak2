#include "port/types.h"
// ppcdiff-coverage: the 5 uncovered instructions are the two ring-index wraps, dead here (k runs over [0, n) and m is that same n)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { int fn_8025E3EC(void* e, int j); int fn_8025E3E0(void* e); void fn_80262BB4(int x); }
struct Ring { GP(GP(void)) a; S32 n; };
struct O { GP(Ring) r; };
extern "C" void fn_8025F918(O* o) {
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
            if (x) fn_80262BB4(x);
        }
        i = ni;
    }
}
