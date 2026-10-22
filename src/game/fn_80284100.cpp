#include "port/types.h"
extern "C" { int fn_80273A7C(void* x); int fn_80274FA8(int a, int b, int c); void fn_80275A18(void* o); void* fn_80275B34(void* o, int i); void fn_80282F20(void* a, int p, void* o); }
struct X { char pad[2]; U16 h2; S32 p4; };
struct O { U16 h0; };
extern "C" int fn_80284100(O* o, X* x, GP(void)* out1, S32* out2) {
    int r = fn_80273A7C(x);
    int p = fn_80274FA8(0x68, r, 0);
    if (!p) return 0;
    int i = 0;
    fn_80275A18(o);
    while (i < o->h0) {
        void* e = fn_80275B34(o, i);
        i++;
        fn_80282F20(e, p, o);
    }
    x->h2 = x->h2 & ~1;
    *out1 = o;
    *out2 = x->p4;
    return 1;
}
