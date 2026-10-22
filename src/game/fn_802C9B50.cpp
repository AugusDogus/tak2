#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { extern GP(void) lbl_80405928; void fn_802C77CC(void* a, void* b); void fn_802C7780(void* a, void* b, int c); void fn_802C7844(void* a); void fn_802C7814(void* a, int b); void fn_802D68E0(void* a); }
struct O { char pad[0x78]; char sub[0x20]; GP(void) p98; S32 c9c; GP(void) pa0; GP(void) pa4; S32 ca8, cac; S32 cb0, cb4; GFN(void, fb8, (int a, int b)); S32 cbc; };
extern "C" void fn_802C9B50(O* o) {
    int t[2];
    void* x = o->p98;
    lbl_80405928 = o;
    if (x) {
        if (*(S16*)((char*)o + 0xb2)) {
            t[0] = o->cb0; t[1] = o->cb4;
            fn_802C77CC(x, t);
        }
        if (*(S16*)((char*)o + 0xaa)) {
            int a = o->ca8; int b = o->cac;
            x = o->p98; int c = o->c9c;
            t[0] = a; t[1] = b;
            fn_802C7780(x, t, c);
        }
    } else {
        if (o->pa4) fn_802C7844(o->pa4);
        if (o->pa0) fn_802C7814(o->pa0, o->c9c);
        if (o->fb8) o->fb8(o->cbc, o->c9c);
    }
    fn_802D68E0((char*)o + 0x78);
    if (lbl_80405928 == o) lbl_80405928 = 0;
}
