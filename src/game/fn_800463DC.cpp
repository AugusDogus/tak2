#include "port/types.h"
// ppcdiff-sweep: args=a1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x80000002 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x80000002 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Wd {
    char data[0x198];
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
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void Resume();   // vtable +0x390
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void OnCancel();   // vtable +0x3e0
    virtual void OnOk();   // vtable +0x3e8
    virtual void On201();   // vtable +0x3f0
    virtual void On202();   // vtable +0x3f8
    virtual void On203();   // vtable +0x400
    virtual void On204();   // vtable +0x408
    virtual void On205();   // vtable +0x410
    virtual void On214();   // vtable +0x418
    virtual void On206();   // vtable +0x420
    virtual void On207();   // vtable +0x428
    virtual void On208();   // vtable +0x430
    virtual void On209();   // vtable +0x438
    virtual void On215();   // vtable +0x440
    virtual void On216();   // vtable +0x448
    virtual void On217();   // vtable +0x450
    virtual void OnPage();   // vtable +0x458
    virtual void OnPage213();   // vtable +0x460
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void On180();   // vtable +0x4b0
};
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // HUD
extern S32 lbl_80404E84;
extern const F32 lbl_8034D4A4[];
extern const F32 lbl_8034D4A8[];
void fn_802CDD90(void*, float, int);
int fn_802CE0CC(void*);
void fn_800680E4(void*, int, int);
}

// Dialog result callback of the memory card screens: close the box and dispatch the button /
// result code to the screen's handler.
extern "C" void fn_800463DC(int result, Wd* w) {
    if (!w) return;
    fn_802CDD90((char*)w + 0xc8f4, lbl_8034D4A4[0], 0);
    switch (result) {
    case 0x128:
        F(Wd*, lbl_80404F64, 0x388c)->Resume();
        F(int, lbl_80404EDC, 0x138) = 2;
        fn_800680E4(lbl_80404F64, -1, 0);
        break;
    case 0x16a:
        lbl_80404E84 = 1;
        F(Wd*, lbl_80404F64, 0x388c)->Resume();
        F(int, lbl_80404EDC, 0x138) = 2;
        fn_800680E4(lbl_80404F64, -1, 0);
        break;
    case 0x208: w->On208(); break;
    case 0x209: w->On209(); break;
    case 0x215: w->On215(); break;
    case 0x216: w->On216(); break;
    case 0x217: w->On217(); break;
    case 0x214: w->On214(); break;
    case 0x206: w->On206(); break;
    case 0x207: w->On207(); break;
    case (int)0x80000002: {
        char* dlg = (char*)w + 0x3b7b0;
        if (fn_802CE0CC(dlg)) fn_802CDD90(dlg, lbl_8034D4A8[0], 0);
        w->OnCancel();
        break;
    }
    case 0x100: w->OnOk(); break;
    case 0x201: w->On201(); break;
    case 0x202: w->On202(); break;
    case 0x203: w->On203(); break;
    case 0x204: w->On204(); break;
    case 0x205: w->On205(); break;
    case 0x180: w->On180(); break;
    }
    if (fn_802CE0CC((char*)w + 0x17400)) {
        switch (result) {
        case (int)0x80000002:
            w->OnCancel();
            break;
        case 0x210:
        case 0x211:
        case 0x212:
            w->OnPage();
            break;
        case 0x213:
            w->OnPage213();
            break;
        }
    }
}
