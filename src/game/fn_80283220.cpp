#include "port/types.h"
extern "C" { int fn_80273A7C(void* x); int fn_80274FA8(int a, int b, int c); void* fn_80275B34(void* o, int i); void fn_802832F0(void* e, int a, void* b); }
struct X { char pad[2]; U16 h2; S32 p4; };
struct O { U16 h0; };
extern "C" int fn_80283220(O* o, X* x, S32* out1, S32* out2) {
    int v;
    if (x->h2 & 1) { *out1 = 0; *out2 = 0; return 1; }
    unsigned short i = 0;
    int p = fn_80274FA8(0x60, fn_80273A7C(x), 0);
    void* e0 = fn_80275B34(o, o->h0);
    void* arr[1];
    arr[0] = e0;
    while (i < o->h0) {
        void* e = fn_80275B34(o, i);
        i++;
        fn_802832F0(e, p, arr);
    }
    x->h2 = x->h2 & ~1;
    *(GP(O)*)out1 = o;
    v = x->p4;
    *out2 = v;
    return 1;
}
