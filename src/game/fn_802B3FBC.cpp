#include "port/types.h"
struct T {
    char pad[0x10];
    F32 f10, f14, f18, f1c, f20;
    S32 i24, i28, i2c;
    F32 f30;
    S32 i34, i38;
};
struct O {
    F32 f0, f4, f8, fc, f10, f14;
    S32 i18, i1c, i20;
    F32 f24;
    char pad[0x68 - 0x28];
    S32 i68;
    char pad2[0x88 - 0x6c];
    S32 i88;
    char pad3[0x260 - 0x8c];
    S32 i260;
};
extern "C" {
extern T gScreenWidth;
extern F32 lbl_803847E4[];
extern F32 lbl_803847E8[];
void* memset(void*, int, unsigned);
void fn_802B6F70(O*, int);
void View__SetViewportRect(O*, float, float, float, float);
}
extern "C" void View__Init(O* o) {
    memset(o, 0, 0x278);
    T* t = &gScreenWidth;
    if (o->f0 != t->f10) { o->f0 = t->f10; o->i88 = 1; o->i68 = 1; }
    float k_f14 = t->f14;
    if (o->f4 != k_f14) { o->f4 = k_f14; o->i88 = 1; o->i68 = 1; }
    float k_f18 = t->f18;
    if (o->f8 != k_f18) { o->f8 = k_f18; o->i88 = 1; o->i68 = 1; }
    float k_f1c = t->f1c;
    if (o->f10 != k_f1c) { o->f10 = k_f1c; o->i88 = 1; }
    float k_f20 = t->f20;
    if (o->f14 != k_f20) { o->f14 = k_f20; o->i88 = 1; }
    int k_i24 = t->i24;
    if (o->i18 != k_i24) { o->i18 = k_i24; o->i88 = 1; }
    o->i1c = t->i28;
    o->i20 = t->i2c;
    o->f24 = t->f30;
    o->i260 = t->i34;
    fn_802B6F70(o, t->i38 & 1);
    float a = lbl_803847E4[0];
    float b = lbl_803847E8[0];
    View__SetViewportRect(o, a, a, b, b);
}
