#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { char* fn_802B7EE4(void); void fn_801BBC00(void* l, void* n); void fn_802B7874(void* p, void* o); int fn_802B7F44(char* g, int a); void fn_802BF3FC(int a, int b); }
struct X { char pad[2]; U16 h2; S32 p4; };
struct O { char pad[8]; S32 c8; S32 cc0; S32 c0c; U16 h10; char pad2[2]; char sub[1]; };
extern "C" int fn_802B7E10(char* o, X* x, GP(void)* out1, S32* out2) {
    int i = 0;
    fn_801BBC00(fn_802B7EE4() + 0x38, o);
    char* p = o + 0x18;
    while (i < *(S32*)(o + 0xc)) {
        fn_802B7874(p, o);
        i++;
        p += 0x48;
    }
    int r = fn_802B7F44(fn_802B7EE4(), *(S32*)(o + 0x10));
    unsigned short h = r;
    *(U16*)(o + 0x10) = h;
    fn_802BF3FC(h, 0x10);
    *(S32*)(o + 8) = 0xffff;
    x->h2 = x->h2 & ~1;
    *out1 = o;
    *out2 = x->p4;
    return 1;
}
