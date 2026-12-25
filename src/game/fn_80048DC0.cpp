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
    virtual void* Resource();   // vtable +0x368
};
struct List {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual unsigned int Count();   // vtable +0x50
    virtual void s10();
    virtual char* Get(unsigned int);   // vtable +0x60
};
extern "C" {
extern GP(List) gInput;
void fn_80043F4C(Wd*);
void CMenuItem_AddChild(void*, void*);         // attach child
void fn_802D24E4(void*, void*, int, int, int, int);
float GetScreenWidthF(void);                // screen width
float GetScreenHeightF(void);                // screen height
void fn_802D3130(void*, float, float);
void CMenuItem_SetColor(void*, float, float, float, float);   // colour
void fn_802D31F4(void*, int);
void fn_802D3024(void*, float, float);
void fn_802D8A88(void*, float);
void fn_802D8ADC(void*, float);
void fn_802D8AF8(void*, float);
void CMenuItem_SetSize(void*, float, float);
void fn_802D8B30(void*, float, float);
void fn_802D8B10(void*, float);
void fn_802D8B20(void*, float);
void Sphere__EnsureAnimSet(void*, int);
}

// Memory card screen setup: background and title text pages, then flag every list entry.
extern "C" void fn_80048DC0(Wd* w) {
    fn_80043F4C(w);
    char* bg = (char*)w + 0x46668;
    CMenuItem_AddChild(w, bg);
    char* txt = (char*)w + 0x46804;
    CMenuItem_AddChild(w, txt);
    fn_802D24E4(bg, w->Resource(), 0x12345678, 0, 1, 1);
    float sw = GetScreenWidthF();
    fn_802D3130(bg, sw, GetScreenHeightF());
    CMenuItem_SetColor(bg, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802D31F4(bg, -0x96);
    fn_802D3024(txt, 0.5f, 0.5f);
    fn_802D8A88(txt, 34.0f);
    fn_802D8ADC(txt, -4.0f);
    fn_802D8AF8(txt, -8.0f);
    CMenuItem_SetSize(txt, 0.5f, 0.5f);
    float x = GetScreenWidthF() * 0.85f;
    fn_802D8B30(txt, x, GetScreenHeightF() * 0.85f);
    fn_802D8B10(txt, GetScreenWidthF() * 0.85f);
    fn_802D8B20(txt, 0.5f);
    Sphere__EnsureAnimSet(txt, 0);
    F(int, w, 0x469f0) = 0;
    for (unsigned int i = 0; i < gInput->Count(); i++) F(int, gInput->Get(i), 0xe0) = 1;
}
