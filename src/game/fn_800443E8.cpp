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
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void Show(int);   // vtable +0x390
};
extern "C" {
extern GP(char) gWorld;              // game globals
extern char lbl_8034CC14[];             // "Move"
extern char lbl_8034CC1C[];             // "Select"
extern char lbl_8034CC24[];             // "Cancel"
void BaseMenu_Transition(void*, float, int);
void fn_802D24E4(void*, void*, int, int, int, int);
float GetScreenWidthF(void);                // screen width
float GetScreenHeightF(void);                // screen height
void fn_802D3130(void*, float, float);
void fn_802D8B10(void*, float);
void fn_802CE048(void*, float, float, float);
void fn_802CE0A8(void*, int, int, int, int);
void fn_802CE024(void*, float, float, float, float);
void fn_802CED8C(void*, float, float, float, float);
void fn_802CEDB0(void*, float, float, float);
void fn_802CEE10(void*, int, int, int, int);
void fn_802CF0D8(void*, void (*)(void), void*);   // result callback
void fn_800463DC(void);
void fn_802CED5C(void*, int);
void fn_802D31F4(void*, int);
void CMenuItem_SetColor(void*, float, float, float, float);   // colour
void fn_802CEE34(void*, float, float, float, float);
void fn_802C8A1C(void*, int, const char*, void*, int);   // button hint
void fn_802C8BDC(void*, float, float, float);
void fn_802C8A14(void*, int);
void fn_802C8E28(void*, int, float, float);
void fn_802CEA2C(void*);
void fn_802CDA1C(void*, float, int);
void fn_802CD864(void*, int);
}

// Show the memory card message box (+0xc8f4) with its button hints; arg is the message id.
extern "C" void fn_800443E8(Scr* s, int msg) {
    char* p = (char*)s;
    F(int, p, 0x4664c) = msg;
    BaseMenu_Transition(p + 0x6548, 0.2f, 0);
    BaseMenu_Transition(p + 0x19c, 0.2f, 0);
    char* box = p + 0xc8f4;
    char* hints = p + 0x12760;
    fn_802D24E4(box, s->Resources(), 9, 0, 1, 1);
    float w = GetScreenWidthF() * 0.7f;
    fn_802D3130(box, w, GetScreenHeightF() * 0.63f);
    fn_802D8B10(p + 0x12574, GetScreenWidthF() * 0.64f);
    fn_802CE048(box, 56.0f, -4.0f, 0.5f);
    fn_802CE0A8(box, 1, 0xff, 2, 2);
    fn_802CE024(box, 0.82f, 0.48f, 0.14f, 1.0f);
    fn_802CED8C(box, 0.8f, 1.0f, 0.8f, 1.0f);
    fn_802CEDB0(box, 28.0f, -4.0f, 0.5f);
    fn_802CEE10(box, 1, 0xff, 2, 2);
    fn_802CF0D8(box, fn_800463DC, p);
    fn_802CED5C(box, 3);
    fn_802D31F4(box, 0x5000);
    CMenuItem_SetColor(box, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802CEE34(box, 0.0f, 0.0f, 0.0f, 48.0f);
    fn_802C8A1C(hints, 0, lbl_8034CC14, s->Resources(), 0x12);
    fn_802C8A1C(hints, 1, lbl_8034CC1C, s->Resources(), 0x17);
    if (gWorld) fn_802C8A1C(hints, 2, lbl_8034CC24, s->Resources(), 0x18);
    fn_802C8BDC(hints, 32.0f, -4.0f, 0.0f);
    fn_802C8A14(hints, 1);
    fn_802C8E28(hints, 0, 0.0f, 8.0f);
    fn_802C8E28(hints, 1, 145.0f, 8.0f);
    fn_802C8E28(hints, 2, 280.0f, 8.0f);
    fn_802CEA2C(box);
    s->Show(msg);
    fn_802CDA1C(box, 0.75f, 0);
    fn_802CD864(box, 1);
}
