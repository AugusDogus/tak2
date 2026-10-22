#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Spr {
    char data[0x198];
    virtual void s0();
    virtual void Init(int tex, int id, int, int, int);   // vtable +0x10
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
    virtual void V78();   // vtable +0x78
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void SetPos(float, float);   // vtable +0xb0
    virtual void s22();
    virtual void SetSize(float, float);   // vtable +0xc0
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void SetAnchor(float, float);   // vtable +0xe0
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
    virtual void SetFlags(int);   // vtable +0x190
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void V1d0();   // vtable +0x1d0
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
    virtual void V3b0(float, float, float, float, float);   // vtable +0x3b0
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void V3e8(float);   // vtable +0x3e8
};
extern "C" char* lbl_80404F64;

// Lay out one HUD entry: icon (image id, square of size `size` at (x, y), centred) and its label
// to the right (offset w), with its two style values and its last parameter (owns its literals).
extern "C" void fn_800612EC(void* self, Spr* icon, int id, Spr* label, float size, float x, float y,
                            float a, float b, float w, float c)
{
    icon->Init(F(int, F(char*, lbl_80404F64, 0x388c), 0x1a8), id, 0, 1, 1);
    icon->V78();
    icon->SetSize(size, size);
    icon->SetAnchor(0.5f, 0.5f);
    icon->SetPos(x, y);
    icon->SetFlags(0x7003);
    label->SetPos(x + w - 0.004f, y);
    label->V3b0(a, b, 0.0f, 0.0f, 0.0f);
    label->SetAnchor(0.5f, 0.5f);
    label->V1d0();
    label->V3e8(c);
    label->SetFlags(0x7005);
}
