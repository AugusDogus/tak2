#include "port/types.h"
// ppcdiff-coverage: the 10 uncovered instructions are the ring-index wraps, dead here (k runs over [0, n), m is that same n; the comparison callee is strcmp)
extern "C" { char* fn_80268D30(void* e); int fn_80190C20(const char* a, const char* b); }
struct Ring { GP(GP(void)) a; S32 n; };
struct O { char pad[0x190]; GP(Ring) r; };
extern "C" void* fn_8025D950(O* o, char* name) {
    int i = 0;
    while (i < o->r->n) {
        Ring* r = o->r; int m = r->n; int k = i;
        while (k < 0) k += m;
        GP(void)* a = r->a;
        while (k >= m) k -= m;
        if (fn_80190C20(fn_80268D30(a[k]), name) == 0) {
            Ring* r2 = o->r; int m2 = r2->n; int k2 = i;
            while (k2 < 0) k2 += m2;
            GP(void)* a2 = r2->a;
            while (k2 >= m2) k2 -= m2;
            return a2[k2];
        }
        i++;
    }
    return 0;
}
