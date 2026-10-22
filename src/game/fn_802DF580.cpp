#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802DF1F0=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
struct V3 { S32 a, b, c; };
struct S {
    S32 i0, i4;
    char pad[0x24 - 8];
    S32 i24;
    char pad2[0x44 - 0x28];
    S32 i44, i48;
    F32 f4c, f50;
    char pad3[0x54 - 0x54];
    char s54[0x74 - 0x54];
    V3 v74;
    F32 f80, f84, f88, f8c;
};
struct D {
    S32 i0, i4, i8, ic, i10;
    F32 f14, f18;
    S32 i1c;
    V3 v20;
    F32 f2c, f30;
};
extern "C" {
int fn_802DF080(void*, void*);
int fn_802DF154(void*, void*);
int fn_802DF1F0(void*, void*);
}
extern "C" int fn_802DF580(void* a, S* s, D* d) {
    int r = fn_802DF080(a, &s->i4);
    d->i4 = r;
    if (r < 0) return 0;
    d->i0 = s->i0;
    d->i8 = fn_802DF154(a, &s->i24);
    int c = 1;
    if (s->i44) c = 0;
    d->ic = c;
    int t = s->i48;
    if (t) t = 1;
    d->i10 = t;
    d->f14 = s->f4c;
    d->f18 = s->f50;
    int k = fn_802DF1F0(a, s->s54);
    d->i1c = k;
    switch (k) {
    case 1: d->v20 = s->v74; break;
    case 3: case 4: case 5: d->f2c = s->f80; d->f30 = s->f84; break;
    case 6: d->f2c = s->f88; d->f30 = s->f8c; break;
    default: break;
    }
    return 1;
}
