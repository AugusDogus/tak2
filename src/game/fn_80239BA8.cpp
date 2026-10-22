#include "port/types.h"
extern "C" { void fn_802B117C(void* a, void* b, int c); void fn_80239C30(void); void fn_802B102C(int a, void* cb, void* o, int d, int e, int f, void* g); }
struct X { char pad[0x174]; S32 p174; };
struct O { S32 pad; S32 p4; S32 p8; };
extern "C" void fn_80239BA8(O* o, X* x, int cb) {
    if (cb) {
        S32* q = &o->p8;
        if (o->p4) { if (o->p8) fn_802B117C((void*)o->p4, q, 0x14); }
        int t = x->p174;
        o->p4 = t;
        fn_802B102C(t, (void*)fn_80239C30, o, 0x64, cb, 0, q);
    }
}
