#include "port/types.h"
struct Gx { S32 a, b, c; };
struct O {
    S32 i0; S32 i4; S32 i8; S32 ic; S32 i10; S32 i14; S32 i18; S32 i1c; S32 i20; unsigned char b24, b25, b26, b27;
    S32 i28, i2c, i30, i34, i38; S32 a3c[8]; S32 a5c[8];
    char pad[0x9c - 0x7c]; U16 h9c, h9e, ha0, ha2; unsigned char ba4;
};
extern "C" {
extern S32 lbl_804058E4;
extern GP(Gx) lbl_80406308;
extern F32 lbl_803849F0[];
void* fn_801BA0CC(int, int);
void fn_801BADE8(void);
void fn_8019DD60(int);
void fn_8019DE3C(int);
void fn_80324848(Gx*, void*, int);
void fn_803249B4(void*);
void fn_802C06D8(void);
void fn_803267BC(int, int, int, int, int, int, int, int, float, float, float);
void fn_80326A10(int, int, int, int);
void fn_80326B10(int, int);
void fn_802C0A08(O*, int, S32*, S32*, S32*, S32*);
void fn_80326BF8(int, int, int, int, int);
void fn_802C0A80(int, S32*);
void fn_80326DFC(int, int, int);
void fn_8032717C(int, int, int);
void fn_80326EEC(int, int, int, int, int, int, int);
void fn_8032488C(void);
void fn_80324860(void);
}
extern "C" void fn_802C06E0(O* o, int idx, int tex)
{
    int sz = 0x2d;
    if (o->ha0 & 2) sz = 0x50;
    if (o->ha2 & 4) sz = sz + sz;
    sz = (sz + 0x1f) & ~0x1f;
    char* buf = (char*)fn_801BA0CC(sz, 0x20);
    int v18;
    int v1c;
    int v20;
    int v24;
    int v28;
    int v2c;
    fn_801BADE8();
    fn_8019DD60(lbl_804058E4 + 0x5c);
    Gx gx;
    fn_80324848(&gx, buf, sz);
    lbl_80406308 = &gx;
    fn_803249B4((void*)fn_802C06D8);
    float k = lbl_803849F0[0];
    float a = (float)o->b27;
    fn_803267BC(idx, o->i28, o->i2c, o->i30, o->i34, 0, o->ba4, o->i38, k, a, k);
    fn_80326A10(idx, o->h9c, o->h9e, o->i10);
    fn_80326B10(idx, o->i0);
    fn_802C0A08(o, idx, &v18, &v1c, &v20, &v24);
    fn_80326BF8(idx, v18, v1c, v20, v24);
    if (o->ha0 & 2) {
        fn_802C0A80(idx, &v28);
        fn_80326DFC(idx, v28, o->i18);
        fn_8032717C(o->i4, v28, o->i20);
    }
    if (o->ha2 & 4) {
        int idx2 = idx + 1;
        float a2 = (float)o->b27;
        fn_803267BC(idx2, o->i28, o->i2c, o->i30, o->i34, 0, o->ba4, o->i38, k, a2, k);
        fn_80326A10(idx2, o->h9c, o->h9e, o->i14);
        if (o->ha0 & 2) fn_80326B10(idx2, o->i0);
        else fn_80326B10(idx2, o->i0 + o->i8);
        fn_802C0A08(o, idx2, &v18, &v1c, &v20, &v24);
        fn_80326BF8(idx2, v18, v1c, v20, v24);
        if (o->ha0 & 2) {
            fn_802C0A80(idx2, &v2c);
            fn_80326DFC(idx2, v2c, o->i1c);
            fn_8032717C(o->i4 + o->ic, v2c, o->i20);
        }
    }
    fn_80326EEC(tex, o->h9c, o->b24 == 1, 0, o->h9e, o->b25 == 1, 0);
    fn_8032488C();
    fn_80324860();
    Gx* g = lbl_80406308;
    int n = g->c - g->a;
    fn_8019DE3C(lbl_804058E4 + 0x5c);
    o->a3c[idx] = (int)buf;
    o->a5c[idx] = n;
}
