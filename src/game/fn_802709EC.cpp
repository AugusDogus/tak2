#include "port/types.h"
extern "C" const float lbl_80383174[]; extern "C" const float lbl_80383178[]; extern "C" const float lbl_8038317C[];
struct V { F32 x, y, z; };
struct O { char pad[0x1c]; F32 f1c; char pad2[0x40]; V a; F32 f6c; V b; F32 f7c; char pad3[0x140]; S32 c0, c4; };
extern "C" void fn_802709EC(O* o, int on, float f1, float f2) {
    if (on) {
        int r;
        if (f2 < -o->f1c) {
            V* p = &o->a;
            float z = lbl_80383174[0];
            p->x = z;
            p->z = lbl_80383178[0];
            p->y = z;
            o->f6c = -f2;
            r = 1;
        } else r = 0;
        o->c0 = r;
        V* q = &o->b;
        float z = lbl_80383174[0];
        q->x = z;
        q->z = lbl_8038317C[0];
        q->y = z;
        o->c4 = 1;
        o->f7c = f1;
    } else {
        o->c4 = on;
        o->c0 = on;
    }
}
