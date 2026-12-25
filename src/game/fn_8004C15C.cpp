#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802CF198=0x102 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x102 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x103 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x103 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x104 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x104 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x105 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x105 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x107 PPC_POKE=a1+0x1a1bc=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x107 PPC_POKE=a1+0x1a1bc=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CF198=0x999
// ppcdiff-run: PPC_SEEDSTUB=1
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
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void VolumeChanged();   // vtable +0x538
    virtual void Toggle();   // vtable +0x540
    virtual void ToggleRumble(int);   // vtable +0x548
};
extern "C" {
extern char lbl_8034CCC0[];
int fn_802CF198(void*);                 // focused button
void fn_801C09A4(const char*, int, float, float);   // play sound
}

// Options screen "right": switch the focused option on or turn its volume up a step (max 1).
extern "C" void fn_8004C15C(Wd* w) {
    switch (fn_802CF198((char*)w + 0xab0c)) {
    case 0x102:
        if (F(int, w, 0x1a1bc)) {
            w->Toggle();
            fn_801C09A4(lbl_8034CCC0, 0, 1.0f, 2.0f);
        }
        break;
    case 0x103:
        F(float, w, 0x1a1d8) += 0.1f;
        F(float, w, 0x1a1d8) = (float)(int)(F(float, w, 0x1a1d8) * 10.0f + 0.5f) * 0.1f;
        if (F(float, w, 0x1a1d8) > 1.0f) {
            F(float, w, 0x1a1d8) = 1.0f;
        } else {
            w->VolumeChanged();
            fn_801C09A4(lbl_8034CCC0, 0, 1.0f, 2.0f);
        }
        break;
    case 0x104:
        F(float, w, 0x1a1dc) += 0.1f;
        F(float, w, 0x1a1dc) = (float)(int)(F(float, w, 0x1a1dc) * 10.0f + 0.5f) * 0.1f;
        if (F(float, w, 0x1a1dc) > 1.0f) {
            F(float, w, 0x1a1dc) = 1.0f;
        } else {
            w->VolumeChanged();
        }
        break;
    case 0x105:
        if (F(int, w, 0x1a1c0)) {
            w->ToggleRumble(0);
            fn_801C09A4(lbl_8034CCC0, 0, 1.0f, 2.0f);
        }
        break;
    case 0x107:
        if (F(int, w, 0x1a1c4)) {
            w->ToggleRumble(1);
            fn_801C09A4(lbl_8034CCC0, 0, 1.0f, 2.0f);
        }
        break;
    }
}
