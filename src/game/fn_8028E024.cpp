#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D62B4[];
extern char lbl_803D6850[];
extern S32 lbl_803D6BE8;
extern S32 lbl_803D681C;
extern GP(char) lbl_804058E4;
extern char lbl_803D5FB8[];
extern char lbl_80405824[];
extern const F32 lbl_80383AEC[];
extern const F32 lbl_80383AF0[];
int fn_802B1C34(int);
void* fn_8029AC10(int);
void* fn_8029AC60(void*, int);
F32* fn_8028AC10(void);
void fn_8028AC1C(Vec3f*, float);  // in a1=3
void fn_802BA2C4(int);
void fn_802B96B4(void);
void fn_802B1920(int, int);
void fn_802B973C(void*);
void fn_802B1CE8(void);
void fn_802B1D78(void);
void fn_802BD578(void*, int);
void fn_802B23A0(int);
void fn_802BA170(void);
F32* fn_802BA2CC(int);
void fn_80297F04(Vec3f*);  // skip a1
void fn_8031F520(void);
void fn_8031EC98(int, int);
void fn_802BD6CC(void*, int, void*);
void fn_8028E4C4(int, int, Vec3f*);  // skip a3
void fn_802BA254(void);
void fn_80297EB0(void);
void fn_802B1C0C(int);
void fn_8028AC74(void);
}
extern "C" void fn_8028E024(char* o)
{
    int found = 0;
    if (!(F(int, lbl_803D62B4, 0x480) != 0 && F(int, lbl_803D62B4, 0x20) != 0)) {
        for (;;) {
            found++;
            if (found > 0x13)
                break;
            if (F(int, lbl_803D62B4 + 0x480, found * 4) != 0 && F(int, lbl_803D62B4 + 0x20, found * 16) != 0)
                break;
        }
    }
    if (found == 0x14)
        return;
    int flag = 0;
    if (fn_802B1C34(9) && lbl_803D6BE8 != 0)
        flag = 1;
    F(int, lbl_803D62B4, 0x5f0) = flag;
    F32* c = (F32*)(o + 0xc);
    F(float, lbl_803D62B4, 0x5f4) = c[4];
    F(float, lbl_803D62B4, 0x5f8) = c[5];
    float d = c[5] - c[4];
    F(float, lbl_803D62B4, 0x5fc) = lbl_80383AEC[0] / d;
    F(float, lbl_803D62B4, 0x5ec) = lbl_80383AF0[0] / c[1];
    Vec3f v;
    Vec3f t2;
    int idx = 0;
    void* h = fn_8029AC10(0);
    while (h != 0 && h != o) {
        idx++;
        h = fn_8029AC60(h, 0);
    }
    if (F(int, lbl_803D62B4, 0x568) != 0) {
        float f13 = F(float, lbl_803D62B4, 0x580);
        float f0 = F(float, lbl_803D62B4, 0x574);
        float f11 = lbl_80383AEC[0];
        if (f13 < f0)
            f11 = f13 / f0;
        else {
            float f12 = F(float, lbl_803D62B4, 0x578);
            if (f13 > f12) {
                float f0b = F(float, lbl_803D62B4, 0x57c);
                f13 = (f13 - f12) / (f0b - f12);
                f11 = f11 - f13;
            }
        }
        float one = lbl_80383AEC[0];
        float a = F(float, lbl_803D62B4, 0x570) - one;
        float f31 = F(float, lbl_803D62B4, 0x56c) - one;
        f31 = f31 * f11 + one;
        float f29 = a * f11 + one;
        v.x = fn_8028AC10()[0] * f31;
        v.y = fn_8028AC10()[1] * f31;
        v.z = fn_8028AC10()[2] * f31;
        v.x = (v.x >= one) ? one : v.x;
        v.y = (v.y >= one) ? one : v.y;
        v.z = (v.z >= one) ? one : v.z;
        Vec3f cp = v;
        fn_8028AC1C(&cp, f29);
    }
    fn_802BA2C4(1);
    fn_802B96B4();
    fn_802B1920(0x18, 1);
    fn_802BA2C4(1);
    fn_802B973C(lbl_803D5FB8);
    fn_802B1CE8();
    fn_802B1D78();
    fn_802BD578(lbl_804058E4, 0xf);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA170();
    fn_802B96B4();
    fn_802B1920(0x15, 0xa);
    fn_802B1920(2, 2);
    fn_802BA2C4(0);
    fn_802BA170();
    F32* m = fn_802BA2CC(0);
    for (int i = 0; i < 16; i++)
        F(float, lbl_803D6850, i * 4) = m[i];
    Vec3f tr(m[12], m[13], m[14]);
    F(Vec3f, lbl_803D6850, 0x40) = tr;
    F(int, lbl_803D6850, -0x120) = 0;
    F(float, lbl_803D6850, 0x4c) = F(float, lbl_803D6850, 0x48);
    t2.x = 0;
    t2.y = 0;
    t2.z = 0;
    F(int, lbl_803D6850, -0x128) = 0;
    fn_80297F04(&t2);
    fn_802B1920(2, 2);
    fn_8031F520();
    fn_8031EC98(9, 3);
    fn_8031EC98(0xb, 3);
    fn_8031EC98(0xd, 2);
    fn_802BD6CC(lbl_804058E4, 1, lbl_80405824);
    for (int i = 0; i <= 0x13; i++) {
        if (F(int, lbl_803D6850, -0x11c + i * 4) != 0)
            fn_8028E4C4(i, idx, &t2);
    }
    fn_802BA2C4(0);
    fn_802BA254();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA254();
    fn_80297EB0();
    fn_802B1C0C(0x16);
    fn_802B1920(6, 1);
    if (lbl_803D681C != 0)
        fn_8028AC74();
}
