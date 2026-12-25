#include "port/types.h"
struct Rec { S32 w0; F32 f4, f8; U8 bc, bd; char pad[2]; };
struct Tb { S32 n; Rec r[1]; };
struct O {
    char pad[4];
    S32 i4;
    S32 i8;
    char pad2[0x18 - 0xc];
    S32 i18;
    char pad3[0x28 - 0x1c];
    S32 i28;
    char pad4[0x30 - 0x2c];
    S32 i30;
    char pad5[0x40 - 0x34];
    S32 i40;
    F32 f44, f48;
    S32 i4c;
    F32 f50, f54;
    S32 i58, i5c, i60, i64, i68, i6c;
};
struct G { char pad[0x2a0]; S32 tables[1]; };
extern "C" {
extern G gParticleSystem;
Tb* dblGetItem(int, int);
int fn_8028E9B0(int, int, int, int, int, int, float, float, float, float, float, int, int, int, int, int, int, int);
}
extern "C" int fn_80295820(O* o) {
    Tb* t = dblGetItem(gParticleSystem.tables[o->i4], o->i8);
    Rec* r = t->r;
    for (int i = 0; i < t->n; i++, r++) {
        float tm = r->f4;
        float step = r->f8 / (float)r->bc;
        int n = r->bc;
        for (int k = 0; k < n; k++) {
            if (!(r->bd & 2)) {
                fn_8028E9B0(o->i4, o->i18, o->i28, o->i30, o->i40, o->i58,
                            o->f44, o->f48, o->f50, o->f54, tm, r->w0, o->i4c, o->i5c, o->i60, o->i64, o->i6c, o->i68);
                tm += step;
            }
        }
    }
    return 1;
}
