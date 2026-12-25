#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802FEFA4=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
extern "C" int fn_802FEFA4(void* e, char* a, char* b);
struct Ring {
    GP(GP(void)) a; S32 n;
    GP(void)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(void)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct O { GP(Ring) r; };
struct V3 { F32 x, y, z; void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
extern "C" int fn_802FC184(O* o, char* a, char* b, V3* out) {
    unsigned n = o->r->n;
    for (unsigned i = 0; i < n; i++) {
        if (fn_802FEFA4(o->r->At(i), a, b)) {
            if (out) out->Zero();
            return i;
        }
    }
    return -1;
}
