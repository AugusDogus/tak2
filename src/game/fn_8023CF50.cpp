#include "port/types.h"
extern "C" { extern S32 lbl_803D6A94; void fn_80239E6C(void* a, int b, int c, int d); void fn_8028060C(void* a, int b, int c, int d); }
struct T { char pad[0xc]; S32 c0c; };
struct U { char pad[0x94]; GP(T) p94; };
struct V { char pad[0x10]; S32 c10; };
struct O { char pad[0x80]; GP(U) p80; char pad2[0x10]; S32 c94; char pad3[8]; GP(void) pa0; GP(V) pa4; };
extern "C" int fn_8023CF50(O* o, int a, int b) {
    void* x;
    if (!o->c94) return 0;
    x = o->pa0;
    if (x) { if (o->p80->p94->c0c == lbl_803D6A94) goto ok; }
    {
        V* y = o->pa4;
        if (y) { if (y->c10) goto ok; }
    }
    return 0;
ok:
    if (x) fn_80239E6C(x, a, b, 0);
    if (o->pa4) {
        int f = 1;
        if (o->pa0 == 0) f = 0;
        fn_8028060C(o->pa4, a, b, f);
    }
    return 1;
}
