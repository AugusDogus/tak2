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
extern F32 lbl_803851F0[];
extern F32 lbl_803851F4[];
extern F32 lbl_803851F8[];
void UiAnimator__ClearKeys(void*);
void fn_802C71CC(void*, int);
void fn_802C71EC(void*, int);
void fn_802C720C(void*, int);
void UiAnimator__Restart(void*, int);
void fn_802C6DA8(void*, float, float);
float GetScreenWidthF(void);
}
struct O { char pad[0x44]; F32 f44; char pad1[0x18]; F32 f60; char pad2[0x164 - 0x64]; GP(char) p164; };
#define P (((O*)w)->p164)
extern "C" void BaseMenu_Transition(W* w, float f, int mode)
{
    if (*(S32*)((char*)w + 0x19c)) {
        char* p = P;
        *(S32*)((char*)w + 0x19c) = 0;
        if (!p) w->A(0);
        switch (mode) {
        case 0:
            UiAnimator__ClearKeys(P + 0xf4);
            fn_802C71CC(P + 0xf4, 1);
            fn_802C6DA8(P + 0xf4, lbl_803851F0[0], lbl_803851F4[0]);
            fn_802C6DA8(P + 0xf4, f, lbl_803851F0[0]);
            UiAnimator__Restart(P + 0xf4, 0);
            UiAnimator__ClearKeys(P + 0x124);
            fn_802C71CC(P + 0x124, 1);
            fn_802C6DA8(P + 0x124, lbl_803851F0[0], lbl_803851F4[0]);
            fn_802C6DA8(P + 0x124, f, lbl_803851F0[0]);
            UiAnimator__Restart(P + 0x124, 0);
            UiAnimator__ClearKeys(P + 0x304);
            fn_802C71CC(P + 0x304, 1);
            fn_802C6DA8(P + 0x304, lbl_803851F0[0], lbl_803851F4[0]);
            fn_802C6DA8(P + 0x304, f * lbl_803851F8[0], lbl_803851F4[0]);
            fn_802C6DA8(P + 0x304, f, lbl_803851F0[0]);
            UiAnimator__Restart(P + 0x304, 0);
            break;
        case 1:
            UiAnimator__ClearKeys(P + 0x1b4);
            fn_802C6DA8(P + 0x1b4, lbl_803851F0[0], ((O*)w)->f44);
            char* q = P + 0x1b4;
            float g = GetScreenWidthF();
            fn_802C6DA8(q, f, g + g);
            fn_802C71EC(P + 0x1b4, 1);
            UiAnimator__Restart(P + 0x1b4, 0);
            UiAnimator__ClearKeys(P + 0x304);
            fn_802C6DA8(P + 0x304, lbl_803851F0[0], ((O*)w)->f60);
            fn_802C6DA8(P + 0x304, f, lbl_803851F0[0]);
            fn_802C720C(P + 0x304, 1);
            UiAnimator__Restart(P + 0x304, 0);
            break;
        }
    }
}
