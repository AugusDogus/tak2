#include "port/types.h"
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
    virtual void Fail(int);   // vtable +0x378
};
extern "C" {
extern char lbl_8034DCDC[];
extern char lbl_8034DCEC[];
extern char lbl_8034D4E4[];
extern char lbl_8034D4FC[];
void fn_802CEA2C(void*);
void fn_802CF558(void*, int);
void fn_802CDFF0(void*, const char*);   // dialog title
void BaseMenu_SetMessage(void*, const char*);   // dialog text
void BaseMenu_AddItem(void*, const char*, int);   // add button
void fn_802CF0E8(void*, int);
}

// Report a memory card error; error 0xe (no card) also offers to continue without saving.
extern "C" void fn_80048D04(Wd* w, int err) {
    w->Fail(err);
    if (err == 0xe) {
        char* d = (char*)w + 0xc8f4;
        fn_802CEA2C(d);
        fn_802CF558(d, 1);
        fn_802CDFF0(d, lbl_8034DCDC);
        BaseMenu_SetMessage(d, lbl_8034DCEC);
        BaseMenu_AddItem(d, lbl_8034D4E4, 0x100);
        BaseMenu_AddItem(d, lbl_8034D4FC, 0x201);
        fn_802CF0E8(d, 0x201);
    }
}
