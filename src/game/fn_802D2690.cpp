#include "port/types.h"
// Widget (vptr +0x198); slot names are placeholders where not known.
struct Widget2 {
    S32 x0[7];
    S32 w, h;                            // +0x1c
    char pad24[0x198 - 0x24];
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
    virtual void SetSize2(float, float);   // +0x80
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void SetPos(float, float);   // +0xa0
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void SetSize(float, float);   // +0xc0
    virtual void s24();
    virtual void SetRot(float);   // +0xd0
    virtual void s26();
    virtual void SetScale(float, float);   // +0xe0
    virtual void SetOffset(float, float);   // +0xe8
    virtual void s29();
    virtual void s30();
    virtual void SetColorF(float, float, float, float);   // +0x100
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void SetColorF2(float, float, float, float);   // +0x120
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void SetCornerColor(int, float, float, float, float);   // +0x140
    virtual void s40();
    virtual void SetCornerPos(int, float, float);   // +0x150
    virtual void SetCornerUV(int, float, float);   // +0x158
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void SetFlags(int);   // +0x190
    virtual void s50();
    virtual void Show();   // +0x1a0
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void SetFont(int, int, int, int);   // +0x1f0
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
    virtual void SetUVRect(float, float, float, float);   // +0x2a0
};
// Widget reset: position, size from w/h, scales, colours, corner colours/positions/uvs, font.
extern "C" void fn_802D2690(Widget2* g)
{
    g->SetPos(0.0f, 0.0f);
    g->SetSize2((float)g->w, (float)g->h);
    g->SetRot(0.0f);
    g->SetScale(0.0f, 0.0f);
    g->SetOffset(0.0f, 0.0f);
    g->SetSize(1.0f, 1.0f);
    g->SetColorF(1.0f, 1.0f, 1.0f, 1.0f);
    g->SetColorF2(1.0f, 1.0f, 1.0f, 1.0f);
    g->SetCornerColor(0, 1.0f, 1.0f, 1.0f, 1.0f);
    g->SetCornerColor(1, 1.0f, 1.0f, 1.0f, 1.0f);
    g->SetCornerColor(2, 1.0f, 1.0f, 1.0f, 1.0f);
    g->SetCornerColor(3, 1.0f, 1.0f, 1.0f, 1.0f);
    g->SetCornerPos(0, 0.0f, 0.0f);
    g->SetCornerPos(1, 0.0f, 0.0f);
    g->SetCornerPos(2, 0.0f, 0.0f);
    g->SetCornerPos(3, 0.0f, 0.0f);
    g->SetCornerUV(0, 0.0f, 0.0f);
    g->SetCornerUV(1, 1.0f, 0.0f);
    g->SetCornerUV(2, 1.0f, 1.0f);
    g->SetCornerUV(3, 0.0f, 1.0f);
    g->SetUVRect(0.0f, 0.0f, 1.0f, 1.0f);
    g->SetFont(0, 0xff, 2, 2);
    g->SetFlags(0);
    g->Show();
}
