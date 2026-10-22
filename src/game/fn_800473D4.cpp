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
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void Status(const char*, const char*);   // vtable +0x3a0
};
struct Card {
    char pad[0xc];
    virtual void c0();
    virtual int Check(int);         // vtable +0x10
};
extern "C" {
extern GP(Card) lbl_804055C0;
extern GP(char) lbl_80404EDC;              // HUD
extern GP(char) lbl_80404F64;              // game globals
struct CardState { char pad[0x28]; S32 saved; };
extern CardState lbl_803C64B4;
struct Timer { S32 a, b, c; U32 ms; };
extern Timer lbl_803D525C;              // frame timer
extern char lbl_8034D1C4[];
void fn_801BC144(int);                  // yield
int fn_80071C78(void*);                 // load the save
void fn_802CDD90(void*, float, int);
void fn_80070A64(void*);
char* fn_802D84AC(void*);
const char* fn_802D6284(const char*, ...);   // format into a static buffer
void fn_802CED68(void*, const char*);   // dialog text
}

// Memory card action "load game": wait up to 1.5 s for the card, load, show "Loading Successful!" for 1 s.
extern "C" void fn_800473D4(Wd* w) {
    float t = 1.5f;
    w->Status("Loading Game", lbl_8034D1C4);
    int r = lbl_804055C0->Check(0);
    while (t > 0.0f && !r) {
        fn_801BC144(0);
        t -= (float)lbl_803D525C.ms * 0.001f;
        r = lbl_804055C0->Check(0);
    }
    lbl_803C64B4.saved = 0;
    r = fn_80071C78(F(void*, lbl_80404EDC, 0x54a4));
    if (!r && !(r = lbl_804055C0->Check(0))) {
        lbl_803C64B4.saved = 1;
        fn_802CDD90((char*)w + 0x19c, 0.0f, 0);
        w->Status("Loading Game", "Loading Successful!");
        t = 1.0f;
        while (t > 0.0f) {
            fn_801BC144(0);
            t -= (float)lbl_803D525C.ms * 0.001f;
        }
        fn_802CDD90((char*)w + 0x19c, 0.0f, 0);
        fn_80070A64(lbl_80404F64);
        return;
    }
    w->Fail(r);
    fn_802CED68((char*)w + 0xc8f4, fn_802D6284("%s  : %s", "Load Failed", fn_802D84AC((char*)w + 0x12574)));
}
