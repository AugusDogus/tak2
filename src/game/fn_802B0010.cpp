#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802B028C=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
struct S { U16 h0; U16 h2; S16 s4; S16 s6; U32 fl; S32 p; };
extern "C" {
extern const F32 lbl_803843E0[];
int fn_802B01FC(S*, int);
int fn_802B028C(S*);
int fn_802AFE64(int);
}
extern "C" void fn_802B0010(S* o, int pa4)
{
    int n = fn_802B01FC(o, pa4);
    if (fn_802B028C(o) == 0) {
        if (o->fl & 0x80)
            o->h0 = o->h0 + n;
        o->h2 = o->h2 - (int)__builtin_fabs((double)n);
        if (fn_802B028C(o))
            o->fl &= ~2u;
    } else if (!(o->fl & 0x800)) {
        int h = o->h0;
        n = h + n;
        if (o->fl & 0x2000) {
            if (o->s6 < 0) {
                if (n < 0) {
                    if (!((float)h <= lbl_803843E0[0]))
                        n = 0;
                }
            } else {
                int r = fn_802AFE64(o->p);
                if (n > r) {
                    if (!((float)h >= (float)r - lbl_803843E0[0]))
                        n = r;
                }
            }
        }
        o->h0 = n;
    }
}
