#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct Ring {
    GP(GP(void)) a; S32 n;
    GP(void)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(void)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
extern "C" void* fn_802FC418(GP(Ring)* o, int k) { return (*o)->At(k); }
