#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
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
    virtual void Back();   // vtable +0x338
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void Fail(int);   // vtable +0x378
    virtual void s111();
    virtual void Error(int);   // vtable +0x388
    virtual void s113();
    virtual void s114();
    virtual void ShowBox(const char*, const char*);   // vtable +0x3a0
};
struct Card {
    char pad[0xc];
    virtual void c0();
    virtual int DeleteFile(int);    // vtable +0x10
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual int Poll(int);          // vtable +0x38
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual int Finish();           // vtable +0x80
};
struct SavePanel { char pad[0x5c]; S32 busy; };
struct Hud { char pad[0x54a4]; GP(SavePanel) panel; };
struct FrontEnd { char pad[8]; S32 busy; };
extern "C" {
extern GP(FrontEnd) lbl_804055B0;
extern GP(Card) lbl_804055C0;
extern GP(Hud) lbl_80404EDC;              // HUD
extern U32 lbl_803D5268[];         // frame time (ms)
extern char lbl_8034D400[];             // "Deleting File"
extern char lbl_8034D410[];             // "The Tak 2: The Staff of Dreams file is being deleted. ..."
void fn_801BC144(int);                  // yield
void fn_80181DD8(void*, int);
void fn_80181DB4(void*, int);
void fn_802CDD90(void*, float, int);
}

// Delete the whole game file from the memory card (progress shown at least 4 s), clear the
// three save slots of the HUD panel, then report an error or go back.
extern "C" void fn_800461A0(Wd* w) {
    w->ShowBox(lbl_8034D400, lbl_8034D410);
    lbl_804055B0->busy = 1;
    int r = lbl_804055C0->DeleteFile(0);
    if (r) {
        w->Fail(r);
        return;
    }
    float t = 0.0f;
    while (!r) {
        fn_801BC144(0);
        t += (float)lbl_803D5268[0] * 0.001f;
        if (!(t <= 4.0f)) break;
        r = lbl_804055C0->Poll(0);
    }
    SavePanel* panel = lbl_80404EDC->panel;
    fn_80181DD8(panel, 0);
    for (int i = 0; i <= 2; i++) fn_80181DB4(panel, i);
    if (!r) {
        panel = lbl_80404EDC->panel;
        fn_80181DD8(panel, 0);
        for (int i = 0; i <= 2; i++) fn_80181DB4(panel, i);
        panel->busy = 0;
        r = lbl_804055C0->Finish();
    }
    lbl_804055B0->busy = 0;
    fn_802CDD90((char*)w + 0x19c, 0.2f, 0);
    fn_802CDD90((char*)w + 0x6548, 0.2f, 0);
    if (r) w->Error(r);
    else w->Back();
}
