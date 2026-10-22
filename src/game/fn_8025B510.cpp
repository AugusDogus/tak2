#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" void fn_8026063C(void* o, int a); extern "C" void fn_80269208(void* p);
struct Ring { GP(GP(void)) a; S32 n; };
struct O { char pad[0x184]; S32 c184; GP(Ring) r; };
extern "C" void fn_8025B510(O* o, int a) {
    o->c184 = 1;
    if (a) fn_8026063C(o, 1);
    fn_8026063C((char*)o + 0xcc, 1);
    int i = 0;
    while (i < o->r->n) {
        int k = i; int nx = i + 1;
        Ring* r = o->r; int m = r->n;
        while (k < 0) k += m;
        GP(void)* v = r->a;
        while (k >= m) k -= m;
        fn_80269208(v[k]);
        i = nx;
    }
}
