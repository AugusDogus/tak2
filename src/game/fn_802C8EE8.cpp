#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct W { char d[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void A(float,float);
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void B(float,float);
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void C(float,float);
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void D(float,float);
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual float E();
    virtual float F();
};
extern "C" {
extern F32 lbl_80385030[];
extern F32 lbl_80385034[];
extern F32 lbl_80385038[];
extern F32 lbl_80385048[];
extern F32 lbl_8038504C[];
extern F32 lbl_80385050[];
float fn_802D8B28(void*);
void fn_802D5154(void*);
}
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
struct O { char pad[0x2c]; F32 f2c, f30; char pad1[0x409c - 0x34]; S32 i409c; };
struct Pr { F32 a, b; };
extern "C" void fn_802C8EE8(O* o)
{
    char* t = (char*)o;
    float f25 = lbl_80385030[0];
    float f23 = lbl_80385034[0];
    float f30 = lbl_80385038[0];
    float f31 = f25;
    float f22 = f23;
    int cnt = 0;
    Pr arr[12];
    for (unsigned i = 0; i <= 11; i++) {
        W* w = (W*)(t + 0x19c + i * 0x540);
        arr[i].a = w->E() + f30;
        arr[i].b = w->F();
        if (Bits(arr[i].a) > 0) {
            float x = arr[i].b;
            if (Bits(x) > 0) {
                cnt++;
                if (f25 < x) f25 = x;
                f31 = f31 + arr[i].a;
            }
        }
    }
    if (*(S32*)&o->f2c == 0) o->f2c = f31;
    if (*(S32*)&o->f30 == 0) o->f30 = f25;
    float f13 = o->f2c;
    if (Bits(f13) < Bits(f31)) f22 = f13 / f31;
    float f0 = o->f30;
    float f2 = f0;
    if (Bits(f0) < Bits(f25)) f23 = f2 / f25;
    float f24 = lbl_80385030[0];
    float f12 = f13 - f31;
    if (cnt > 2) {
        if (Bits(f12) > 0) f24 = f12 / (float)(cnt - 1);
    }
    float f21 = f2 * lbl_80385048[0];
    float f28 = lbl_80385030[0];
    if (cnt == 2) {
        f28 = f12 * lbl_8038504C[0];
        f24 = f28;
    } else if (cnt == 1) {
        f28 = f12 * lbl_80385048[0];
    }
    float f27 = lbl_80385030[0];
    float f26 = lbl_80385048[0];
    float f20 = lbl_80385050[0];
    for (unsigned i = 0; i <= 11; i++) {
        float g30 = *(F32*)(t + 0x6d0 + i * 0x540);
        float g29 = *(F32*)(t + 0x6d4 + i * 0x540);
        if (g30 == f27) g30 = lbl_80385034[0];
        if (g29 == f27) g29 = lbl_80385034[0];
        W* w = (W*)(t + 0x19c + i * 0x540);
        if (o->i409c == 0) {
            float a = arr[i].a;
            if (Bits(a) > 0 && *(S32*)&arr[i].b > 0) {
                f28 = a * f26 + f28;
                w->A(a, f25);
                w->B(f28 * f22, f21 * f23);
                w->C(f22 * g30, f23 * g29);
                w->D(f26, f26);
                f28 = arr[i].a * f26 + f28 + f24;
            }
        } else {
            w->A(arr[i].a, f25);
            float f31b = w->E();
            float h = fn_802D8B28(t + 0x4e4 + i * 0x540);
            w->B(f31b * (h * f20), f27);
            w->C(g30, g29);
            w->D(f27, f27);
        }
    }
    fn_802D5154(o);
}
