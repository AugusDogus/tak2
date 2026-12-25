#include "port/types.h"
extern "C" { void fn_802C0C7C(void* p); void fn_802C0E3C(void* p); }
struct P4 { char pad[0x18]; GP(char) e18; char pad2[0x16 - 0x0 + 0x0]; };
struct X { char pad[0x24]; S32 c24; char pad2[4]; GP(char) p2c; char pad3[8]; S32 c38; };
struct O { char pad[4]; GP(char) p4; char pad2[0xc]; GP(GP(X)) p14; };
extern "C" void fn_8027FE8C(O* o, int v) {
    unsigned k = 0;
    while (k < *(U16*)(o->p4 + 0x32)) {
        int off = k * 0x18;
        char* e = *(GP(char)*)(o->p4 + 0x18);
        
        unsigned h = *(U16*)(off + (int)e + 0x14);
        fn_802C0C7C(o->p14 + k); unsigned nk = k + 1;
        for (unsigned m = 0; m < h; m++) {
            X* x = o->p14[k];
            *(S32*)(x->p2c + (m * x->c24 + x->c38)) = v;
        }
        fn_802C0E3C(o->p14 + k);
        k = nk;
    }
}
