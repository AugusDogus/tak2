#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Wd;
typedef void (Wd::*Action)();
struct Panel { char pad[0x48]; S32 cur; };
struct Hud { char p[0x54a4]; GP(Panel) panel; };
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
    virtual void s110();
    virtual void Error(int);   // vtable +0x380
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void ShowBox(const char*, const char*);   // vtable +0x3a0
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void Message(Action);   // vtable +0x3d0
};
struct Card {
    char pad[0xc];
    virtual void c0();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual int Format();           // vtable +0x50
};
extern "C" {
extern GP(char) lbl_804055B0;
extern GP(Card) lbl_804055C0;
extern GP(Hud) lbl_80404EDC;              // HUD
extern S32 lbl_80404E94;
extern Action lbl_8034D30C[];             // message id
extern char lbl_8034D3A4[];             // "Formatting"
extern char lbl_8034D1C4[];             // "Please wait..."
extern char lbl_8034D3B0[];             // "Format Successful"
extern const F32 lbl_8034D3C4[];
extern F32 lbl_8034D3C8[];
extern const F32 lbl_8034D3CC[];
void fn_801BC184(float);                // wait
int fn_802CE0CC(void*);
void fn_802CDD90(void*, float, int);
}

// Format the memory card: show progress, report errors (other than 2), then go back (or show
// the message for a fresh card and mark the card ready).
extern "C" void fn_80045DC8(Wd* w) {
    F(int, lbl_804055B0, 0x8) = 1;
    w->ShowBox(lbl_8034D3A4, lbl_8034D1C4);
    fn_801BC184(lbl_8034D3C4[0]);
    int r = lbl_804055C0->Format();
    F(int, lbl_804055B0, 0x8) = 0;
    if (r && r != 2) {
        w->Error(r);
        return;
    }
    char* box = (char*)w + 0x19c;
    fn_802CDD90(box, lbl_8034D3C8[0], 0);
    w->ShowBox(lbl_8034D3A4, lbl_8034D3B0);
    fn_801BC184(lbl_8034D3CC[0]);
    fn_802CDD90(box, lbl_8034D3C8[0], 0);
    if (F(int, w, 0x46648)) {
        char* pg = (char*)w + 0x17400;
        if (fn_802CE0CC(pg)) fn_802CDD90(pg, lbl_8034D3C8[0], 0);
        w->Back();
    } else {
        Action m = lbl_8034D30C[0];
        lbl_80404EDC->panel->cur = 0;
        w->Message(m);
    }
    if (!F(int, w, 0x46648)) lbl_80404E94 = 1;
}
