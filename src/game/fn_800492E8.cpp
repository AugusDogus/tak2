#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pair { S32 a, b; };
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
    virtual void FormatFailed(int);   // vtable +0x380
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void Status(const char*, const char*);   // vtable +0x3a0
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void Message(Pair);   // vtable +0x3d0
};
struct Card {
    char data[0xc];
    virtual void s0();
    virtual int Check(int);   // vtable +0x10
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual int Format();   // vtable +0x50
};
struct Busy { S32 a, b, flag; };
extern "C" {
extern GP(Busy) lbl_804055B0;
extern GP(Card) lbl_804055C0;
extern S32 lbl_80404E94;
extern char lbl_8034D3A4[];
extern char lbl_8034D1C4[];
extern char lbl_8034D3B0[];
extern Pair lbl_8034DDBC[];             // message id
extern F32 lbl_8034DDE4[];
extern F32 lbl_8034DDE8[];
extern F32 lbl_8034DDEC[];
void fn_801BC184(float);                // wait
void fn_802CDD90(void*, float, int);
}

// Format the memory card, then report success.
extern "C" void fn_800492E8(Wd* w) {
    lbl_804055B0->flag = 1;
    w->Status(lbl_8034D3A4, lbl_8034D1C4);
    fn_801BC184(lbl_8034DDE4[0]);
    int r = lbl_804055C0->Format();
    lbl_804055B0->flag = 0;
    if (r != 0 && r != 2) {
        w->FormatFailed(r);
        return;
    }
    fn_802CDD90((char*)w + 0x19c, lbl_8034DDE8[0], 0);
    w->Status(lbl_8034D3A4, lbl_8034D3B0);
    fn_801BC184(lbl_8034DDEC[0]);
    fn_802CDD90((char*)w + 0x19c, lbl_8034DDE8[0], 0);
    w->Message(lbl_8034DDBC[0]);
    lbl_80404E94 = 1;
}
