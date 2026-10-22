#include "port/types.h"
struct S {
    S32 i0;
    F32 f4, f8;
    unsigned char b0c, b0d, b0e, b0f;
    S32 i10;
    char pad[4];
    F32 f18, f1c, f20, f24, f28;
};
struct O {
    S32 i0;
    F32 f4, f8, fc;
    S32 i10, i14;
    F32 f18, f1c, f20, f24, f28, f2c, f30;
    S32 i34;
    char s38[0x30];
    char s68[0x20];
    unsigned char b88, b89, b8a, b8b;
    S32 i8c, i90, i94;
};
extern "C" {
extern F32 lbl_8038A334[];
extern F32 lbl_8038A340[];
extern F32 lbl_8038A344[];
int fn_8029F2E4(int, int, int, int, char*, char*, char*, int);
}
extern "C" int fn_802F1B8C(O* o, S* s, float scale) {
    o->i0 = s->i0;
    float k = lbl_8038A334[0];
    float t = scale * k;
    o->b88 = s->b0c;
    o->b89 = s->b0d;
    o->b8a = s->b0e;
    o->b8b = s->b0f;
    int c = *(S32*)&o->b88;
    o->i94 = c;
    o->i8c = c;
    o->i90 = c;
    float a = s->f8;
    o->f8 = a * t;
    o->f4 = a * k;
    o->fc = s->f4;
    o->i10 = s->i10;
    o->f18 = s->f18;
    o->f1c = s->f1c;
    o->i14 = s->f18 != s->f1c;
    o->f24 = s->f20;
    o->f28 = s->f24;
    o->f20 = (float)s->b0f * lbl_8038A340[0];
    o->f2c = lbl_8038A344[0];
    o->f30 = s->f28;
    int r = fn_8029F2E4(o->i0, 0x44, 0x8000, 0x123, o->s38, o->s68, (char*)&o->b88, -1);
    o->i34 = r;
    return r;
}
