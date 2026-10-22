#include "port/types.h"
extern "C" { void fn_80275A18(void* o); int fn_80273A7C(void* x); int fn_80274FA8(int a, int b, int c); void* fn_80275B34(void* o, int i); void fn_80283190(void* a, int p); }
struct X { char pad[2]; U16 h2; S32 p4; };
struct O { U16 h0; };
extern "C" int fn_802830C8(O* o, X* x, GP(void)* out1, S32* out2) {
    fn_80275A18(o);
    int p = fn_80274FA8(0x22, fn_80273A7C(x), 0);
    if (!p) p = fn_80274FA8(0x23, fn_80273A7C(x), 0);
    unsigned short i = 0;
    while (i < o->h0) {
        void* e = fn_80275B34(o, i);
        fn_80283190(e, p);
        i = i + 1;
    }
    x->h2 = x->h2 & ~1;
    *out1 = o;
    *out2 = x->p4;
    return 1;
}
