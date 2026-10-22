#include "port/types.h"
// Text widget (vptr +0x198); slot names are placeholders except where noted.
struct TextWidget {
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
    virtual void SetFlags(int);   // +0x1e8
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
    virtual void SetFont(int, float, float);   // +0x330
    virtual void s102();
    virtual void Clear();   // +0x340
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void Update();   // +0x368
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void SetF118(float);   // +0x3b8
    virtual void s119();
    virtual void SetF120(float);   // +0x3c8
    virtual void s121();
    virtual void SetF122(float);   // +0x3d8
    virtual void s123();
    virtual void SetF124(float);   // +0x3e8
    virtual void s125();
    virtual void SetF126(float);   // +0x3f8
    virtual void s127();
    virtual void SetF128(float, float);   // +0x408
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void SetF132(float);   // +0x428
    virtual void SetF133(float);   // +0x430
};
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_8038540C[];
int fn_802C792C(void);                   // default font
void fn_802D2690(TextWidget*);           // base init
}
// Text widget init: base init, then default font, sizes and spacing.
extern "C" void fn_802D6DF4(TextWidget* w)
{
    fn_802D2690(w);
    w->Clear();
    w->SetFont(fn_802C792C(), lbl_8038540C[0], lbl_8038540C[0]);
    w->SetFlags(0x80);
    w->SetF118(lbl_8038540C[0]);
    w->SetF120(lbl_8038540C[0]);
    w->SetF132(lbl_8038540C[0]);
    w->SetF122(lbl_8038540C[0]);
    w->SetF124(lbl_8038540C[0]);
    w->SetF126(lbl_8038540C[0]);
    w->SetF128(lbl_8038540C[0], lbl_8038540C[0]);
    w->SetF133(lbl_8038540C[0]);
    F(int, w, 0x1d0) = 1;
    w->Update();
}
