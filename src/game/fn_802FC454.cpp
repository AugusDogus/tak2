#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" int fn_80190D44(char* a, char* b);
struct E { char pad[0x2cc]; GP(char) p2cc; };
struct Ring {
    GP(GP(E)) a; S32 n;
    GP(E)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(E)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct O { GP(Ring) r; };
extern "C" int fn_802FC454(O* o, char* key) {
    int n = o->r->n;
    for (int i = 0; i < n; i++) {
        E* e = o->r->At(i);
        if (e->p2cc && fn_80190D44(e->p2cc, key) == 0) return i;
    }
    return -1;
}
