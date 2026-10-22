#include "port/types.h"
extern "C" { extern S32 lbl_804058EC; extern U16 lbl_804060BC; int fn_802B874C(void); int fn_802B871C(void); int fn_802B8728(void); char* fn_802C15D8(int g, int s); void fn_80320CB8(int a, int b, int c, int d); void fn_80320D68(int a, int b, int c, int d); void fn_803213DC(int a, int b); void fn_803205B4(void); }
struct P { U16 h0; char pad[2]; GP(char) p4; };
extern "C" void fn_802C03B8(void) {
    int g = lbl_804058EC;
    int s = lbl_804060BC;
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
    fn_80320CB8(0, 0, *(U16*)(r + 0x9c), *(U16*)(r + 0x9e));
    fn_80320D68(*(U16*)(r + 0x9c), *(U16*)(r + 0x9e), 4, 0);
    fn_803213DC(*(S32*)r, 0);
    fn_803205B4();
}
