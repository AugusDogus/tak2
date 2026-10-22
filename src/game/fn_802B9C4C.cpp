#include "port/types.h"
struct M4 { F32 f[16]; };
struct Ent { S32 a, b, c; GP(S32) p; S32 e, g; };
extern "C" {
extern S32 lbl_804058D8;
extern S32 lbl_804060B8;
extern Ent lbl_803DAF58[];
void fn_8030E18C(M4*);
void fn_802B97D8(M4*);
}
extern "C" void fn_802B9C4C(float f1, float f2, float f3, float f4) {
    if (f3 != f4) {
        M4 m;
        fn_8030E18C(&m);
        int i = lbl_804058D8;
        lbl_804060B8 = 0;
        *lbl_803DAF58[i].p = 0;
        M4 c = m;
        m.f[1] = c.f[4]; m.f[2] = c.f[8]; m.f[3] = c.f[12];
        m.f[4] = c.f[1]; m.f[5] = c.f[5]; m.f[6] = c.f[9]; m.f[7] = c.f[13];
        m.f[8] = c.f[2]; m.f[9] = c.f[6]; m.f[10] = c.f[10]; m.f[11] = c.f[14];
        m.f[12] = c.f[3]; m.f[13] = c.f[7]; m.f[14] = c.f[11];
        fn_802B97D8(&m);
    }
}
