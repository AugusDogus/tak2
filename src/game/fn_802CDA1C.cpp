#include "port/types.h"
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
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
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
    virtual void A(int);
};
extern "C" {
extern F32 lbl_803851BC[];
extern F32 lbl_803851C0[];
extern F32 lbl_803851C4[];
extern F32 lbl_803851C8[];
extern F32 lbl_803851CC[];
extern F32 lbl_803851D0[];
extern F32 lbl_803851D4[];
extern F32 lbl_803851D8[];
extern F32 lbl_803851DC[];
extern F32 lbl_803851E0[];
extern F32 lbl_803851E4[];
extern F32 lbl_803851E8[];
extern F32 lbl_803851EC[];
void UiAnimator__ClearKeys(void*);
void fn_802C71CC(void*, int);
void fn_802C720C(void*, int);
void UiAnimator__Restart(void*, int);
void fn_802C6DA8(void*, float, float);
float GetScreenWidthF(void);
}
struct O { char pad[0x60]; F32 f60; char pad2[0x164 - 0x64]; GP(char) p164; };
#define P (((O*)w)->p164)
extern "C" void fn_802CDA1C(W* w, float f, int mode)
{
    if (*(S32*)((char*)w + 0x19c) == 0) {
        char* p = P;
        *(S32*)((char*)w + 0x19c) = 1;
        if (!p) w->A(0);
        switch (mode) {
        case 0: {
            UiAnimator__ClearKeys(P + 0x124);
            fn_802C71CC(P + 0x124, 1);
            fn_802C6DA8(P + 0x124, lbl_803851BC[0], lbl_803851BC[0]);
            float f30 = f * lbl_803851C0[0];
            fn_802C6DA8(P + 0x124, f30, lbl_803851C4[0]);
            float f31 = f * lbl_803851C8[0];
            fn_802C6DA8(P + 0x124, f31, lbl_803851CC[0]);
            float f29 = lbl_803851D0[0];
            float f28 = f * f29;
            fn_802C6DA8(P + 0x124, f28, lbl_803851D4[0]);
            fn_802C6DA8(P + 0x124, f, lbl_803851D8[0]);
            UiAnimator__Restart(P + 0x124, 0);
            UiAnimator__ClearKeys(P + 0xf4);
            fn_802C71CC(P + 0xf4, 1);
            fn_802C6DA8(P + 0xf4, lbl_803851BC[0], lbl_803851BC[0]);
            fn_802C6DA8(P + 0xf4, f30, f29);
            fn_802C6DA8(P + 0xf4, f31, lbl_803851DC[0]);
            fn_802C6DA8(P + 0xf4, f28, lbl_803851E0[0]);
            fn_802C6DA8(P + 0xf4, f, lbl_803851D8[0]);
            UiAnimator__Restart(P + 0xf4, 0);
            UiAnimator__ClearKeys(P + 0x304);
            fn_802C6DA8(P + 0x304, lbl_803851BC[0], lbl_803851BC[0]);
            fn_802C6DA8(P + 0x304, f * lbl_803851E4[0], lbl_803851D8[0]);
            UiAnimator__Restart(P + 0x304, 0);
            UiAnimator__ClearKeys(P + 0x214);
            fn_802C71CC(P + 0x214, 1);
            fn_802C6DA8(P + 0x214, lbl_803851BC[0], lbl_803851E8[0]);
            fn_802C6DA8(P + 0x214, f * lbl_803851EC[0], lbl_803851BC[0]);
            UiAnimator__Restart(P + 0x214, 0);
            break;
        }
        case 1: {
            UiAnimator__ClearKeys(P + 0x1b4);
            char* q = P + 0x1b4;
            float g = GetScreenWidthF();
            float ng = -g;
            fn_802C6DA8(q, lbl_803851BC[0], ng + ng);
            fn_802C6DA8(P + 0x1b4, f, lbl_803851BC[0]);
            fn_802C720C(P + 0x1b4, 1);
            UiAnimator__Restart(P + 0x1b4, 0);
            UiAnimator__ClearKeys(P + 0x304);
            fn_802C6DA8(P + 0x304, lbl_803851BC[0], ((O*)w)->f60);
            fn_802C6DA8(P + 0x304, f, lbl_803851D8[0]);
            fn_802C720C(P + 0x304, 1);
            UiAnimator__Restart(P + 0x304, 0);
            break;
        }
        }
    }
}
