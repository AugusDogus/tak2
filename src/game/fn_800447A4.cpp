#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Scr {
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
    virtual void* Resources();   // vtable +0x368
};
extern "C" {
extern char lbl_8034D1B4[];             // "Accessing Data"
extern char lbl_8034D1C4[];             // "Please wait...\nDo not remove the Memory Card ..."
void BaseMenu_Transition(void*, float, int);
void fn_802D24E4(void*, void*, int, int, int, int);
float GetScreenWidthF(void);                // screen width
void fn_802D3130(void*, float, float);
void fn_802D0754(void*, float, float);
void fn_802D079C(void*, float, float, float, float);
void fn_802CE024(void*, float, float, float, float);
void fn_802D07C0(void*, int, int, int, int);
void fn_802CE048(void*, float, float, float);
void fn_802CE0A8(void*, int, int, int, int);
void fn_802CDFF0(void*, const char*);   // dialog title
void fn_802D0730(void*, const char*);   // dialog text
void CMenuItem_SetColor(void*, float, float, float, float);   // colour
void fn_802D30A8(void*, float, float);
void fn_802D31F4(void*, int);
void fn_802CDA1C(void*, float, int);
}

// Show the "Accessing Data / Please wait" memory card box (+0x6548).
extern "C" void fn_800447A4(Scr* s) {
    char* p = (char*)s;
    BaseMenu_Transition(p + 0x19c, 0.2f, 0);
    char* box = p + 0x6548;
    fn_802D24E4(box, s->Resources(), 9, 0, 1, 1);
    float w = GetScreenWidthF() * 0.5f;
    fn_802D3130(box, w, GetScreenWidthF() * 0.45f);
    fn_802D0754(box, 30.0f, -4.0f);
    fn_802D079C(box, 1.0f, 0.75f, 0.3f, 1.0f);
    fn_802CE024(box, 0.82f, 0.48f, 0.14f, 1.0f);
    fn_802D07C0(box, 1, 0xff, 2, 2);
    fn_802CE048(box, 64.0f, -4.0f, 0.5f);
    fn_802CE0A8(box, 1, 0xff, 2, 2);
    fn_802CDFF0(box, lbl_8034D1B4);
    fn_802D0730(box, lbl_8034D1C4);
    CMenuItem_SetColor(p + 0x9458, 1.0f, 1.0f, 1.0f, 1.0f);
    CMenuItem_SetColor(box, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802D30A8(p + 0xc1c8, 0.0f, 20.0f);
    fn_802D31F4(box, 0x6000);
    fn_802CDA1C(box, 0.75f, 0);
}
