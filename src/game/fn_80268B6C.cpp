#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
extern "C" { extern const F32 lbl_80381EAC[]; extern const F32 lbl_80381EB0[]; extern const F32 lbl_80381EB4[]; void fn_802628EC(void* p, float a, float b); }
struct P { char pad[0x20]; S32 c20, c24; };
struct O { char pad[8]; GP(P) p8; char pad2[0x2c]; F32 f38, f3c; };
extern "C" void fn_80268B6C(O* o) {
    if (o->p8) {
        float k = o->p8->c20 ? lbl_80381EAC[0] : lbl_80381EB0[0];
        float x = o->f38;
        P* p = o->p8;
        float y = o->f3c;
        if (__builtin_fabsf(k - x) < lbl_80381EB4[0]) {
            float k2 = p->c24 ? lbl_80381EAC[0] : lbl_80381EB0[0];
            float yy = o->f3c;
            if (__builtin_fabsf(k2 - yy) < lbl_80381EB4[0]) return;
            y = yy;
        }
        fn_802628EC(p, x, y);
    }
}
