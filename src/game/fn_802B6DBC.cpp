#include "port/types.h"
struct O {
    char pad[0x10];
    F32 f10, f14;
    S32 i18;
    char sub1c[4];
    S32 i20;
    F32 f24;
    char pad2[0x6c - 0x28];
    char sub6c[0x10];
    S32 i7c;
    char pad3[0x88 - 0x80];
    S32 i88;
    char pad4[0x24c - 0x8c];
    S32 a24c, a250;
    char pad5[0x268 - 0x254];
    S32 i268, i26c, i270, i274;
};
extern "C" {
void View__UpdateFrustum(O*);
void fn_802BA2C4(int);
float* View__ApplyProjection(O*);
void MatrixStack__Load(float* m);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void fn_802B1D44(int);
void fn_802B1D28(int);
void RenderState__Change(int, int);
int fn_802B1F64(float);
int Gfx__PackColor(char*);
void fn_802B9EA4(char*);
}
extern "C" int View__Apply(O* o) {
    o->i268 = 1;
    if (o->i88) {
        View__UpdateFrustum(o);
        o->i26c = o->i18;
        o->i270 = o->a24c;
        o->i274 = o->a250;
    }
    fn_802BA2C4(0);
    MatrixStack__Load(View__ApplyProjection(o));
    fn_802B1D44(9);
    RenderState__Change(9, o->i18);
    if (o->i18) {
        RenderState__Change(0xc, fn_802B1F64(o->f10));
        RenderState__Change(0xd, fn_802B1F64(o->f14));
        RenderState__Change(0xb, Gfx__PackColor(o->sub1c));
        RenderState__Change(0xa, o->i20);
        RenderState__Change(0xe, fn_802B1F64(o->f24));
    } else {
        fn_802B1D28(9);
    }
    if (o->i7c) fn_802B9EA4(o->sub6c);
    o->i268 = 0;
}
