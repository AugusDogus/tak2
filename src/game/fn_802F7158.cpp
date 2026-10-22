#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the index wraps (k runs 0..n-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" void fn_802F6978(void* x);
struct Ring { GP(GP(void)) a; S32 n; };
struct O { char pad[0x1c]; GP(Ring) r; };
extern "C" void fn_802F7158(O* o) {
    int i = 0;
    while (i < o->r->n) {
        int k = i; int nx = k + 1;
        Ring* r = o->r; int n = r->n;
        while (k < 0) k += n;
        GP(void)* a = r->a;
        while (k >= n) k -= n;
        fn_802F6978(a[k]);
        i = nx;
    }
}
