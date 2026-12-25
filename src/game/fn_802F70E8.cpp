#include "port/types.h"
struct Big { char d[0x28]; };
struct Ring {
    GP(GP(void)) a; S32 n;
    GP(void)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(void)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct O { char pad[0x1c]; GP(Ring) r; };
extern "C" Big* fn_802F5978(Big* b, void* a);
extern "C" Big* fn_802F70E8(O* o, int k) {
    Big* b = new Big;
    return fn_802F5978(b, o->r->At(k));
}
