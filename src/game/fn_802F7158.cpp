#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the index wraps (k runs 0..n-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" void fn_802F6978(void* x);
struct Ring {
    GP(GP(void)) a; S32 n;
    int Count() const { return n; }
    GP(void)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(void)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct RingRef {
    GP(Ring) r;
    int Count() const { return r->Count(); }
    GP(void)& At(int k) { return r->At(k); }
};
struct O { char pad[0x1c]; RingRef r; };
extern "C" void fn_802F7158(O* o) {
    for (int i = 0; i < o->r.Count(); i++) fn_802F6978(o->r.At(i));
}
