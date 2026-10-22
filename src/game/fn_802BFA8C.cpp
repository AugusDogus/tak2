#include "port/types.h"
extern "C" { extern S32 lbl_804058EC; int fn_802B874C(void); int fn_802B871C(void); int fn_802B8728(void); char* fn_802C15D8(int g, int s); }
struct P { U16 h0; char pad[2]; GP(char) p4; };
struct X { U32 fl; char pad[8]; S32 c0c; char pad2[0xc]; S32 c1c; };
extern "C" int fn_802BFA8C(int s, X* x) {
    int g = lbl_804058EC;
    if (fn_802B874C()) {
        fn_802B871C();
        if (s == fn_802B8728()) s = fn_802B871C();
    }
    P* p = (P*)fn_802C15D8(g, s);
    char* r;
    if (!p) r = 0;
    else {
        r = 0;
        if (p->p4) r = p->p4 + (s - p->h0) * 0xa8;
    }
    *(S32*)r = x->c0c;
    unsigned m = x->fl & 0x38;
    if (m == 8 || m == 0x28) *(S32*)(r + 4) = x->c1c;
    *(U16*)(r + 0xa2) = *(U16*)(r + 0xa2) | 8;
    return 1;
}
