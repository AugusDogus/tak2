#include "port/types.h"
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
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void SetPos(float, float);   // vtable +0xa0
    virtual void s20();
    virtual void Vb0(float, float);   // vtable +0xb0
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void Ve0(float, float);   // vtable +0xe0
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
    virtual void V1f0(int, int, int, int);   // vtable +0x1f0
    virtual void s62();
    virtual void s63();
    virtual float X();   // vtable +0x208
    virtual float Y();   // vtable +0x210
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
    virtual int Tex();   // vtable +0x350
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
    virtual void s117();
    virtual void V3b8(float);   // vtable +0x3b8
    virtual void s119();
    virtual void V3c8(float);   // vtable +0x3c8
};

// Set icon n (1..3) to image id at its slot position and lay its label out beside it (owns its
// literals).
extern "C" void fn_80060478(Spr* s, int n, int id)
{
    float x, y;
    Spr* label = 0;
    Spr* icon = 0;
    x = y = 0.0f;
    switch (n) {
    case 1:
        x = 0.15f; label = (Spr*)((char*)s + 0xd30); y = 0.85f; icon = (Spr*)((char*)s + 0x85c);
        break;
    case 2:
        x = 0.45f; label = (Spr*)((char*)s + 0xf1c); y = 0.85f; icon = (Spr*)((char*)s + 0x9f8);
        break;
    case 3:
        x = 0.75f; label = (Spr*)((char*)s + 0x1108); y = 0.85f; icon = (Spr*)((char*)s + 0xb94);
        break;
    }
    if (!icon) return;
    icon->Init(s->Tex(), id, 0, 1, 1);
    icon->Ve0(0.5f, 0.5f);
    icon->Vb0(x, y);
    if (!label) return;
    label->SetPos(icon->X() + 8.0f, icon->Y() * 0.5f);
    label->Ve0(0.0f, 0.5f);
    label->V3b8(45.0f);
    label->V3c8(-4.0f);
    label->V1f0(1, 0xff, 2, 2);
}
