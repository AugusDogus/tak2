#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" int fn_80190D44(char* a, char* b);
struct E { char pad[0x2cc]; GP(char) p2cc; };
struct Ring { GP(GP(E)) a; S32 n; };
struct O { GP(Ring) r; };
extern "C" int fn_802FC454(O* o, char* key) {
    int i = 0;
    int n = o->r->n;
    if (i < n) {
        do {
            Ring* r = o->r; int m = r->n; int k = i;
            while (k < 0) k += m;
            GP(E)* a = r->a;
            while (k >= m) k -= m;
            E* e = a[k];
            if (e->p2cc) { if (fn_80190D44(e->p2cc, key) == 0) return i; }
            i++;
        } while (i < n);
    }
    return -1;
}
