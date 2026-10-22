#include "port/types.h"
extern "C" { int fn_80273A7C(void* x); int fn_80274FA8(int a, int b, int c); void fn_80282010(void* a, void* b, int c); void fn_8028216C(void* o); }
struct X { char pad[2]; U16 h2; S32 p4; };
extern "C" int fn_80284080(void* o, X* x, GP(void)* out1, S32* out2) {
    int r = fn_80273A7C(x);
    int p = fn_80274FA8(0x60, r, 0);
    fn_80282010(o, o, p);
    fn_8028216C(o);
    x->h2 = x->h2 & ~1;
    *out1 = o;
    *out2 = x->p4;
    return 1;
}
