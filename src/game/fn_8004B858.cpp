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
    virtual int Active();   // vtable +0x370
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void Up();   // vtable +0x3b0
    virtual void Down();   // vtable +0x3b8
    virtual void Left();   // vtable +0x3c0
    virtual void Right();   // vtable +0x3c8
    virtual void Back();   // vtable +0x3d0
    virtual void Select();   // vtable +0x3d8
};
struct Pads {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual int Connected(int);   // vtable +0x38
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void* Get(int);   // vtable +0x58
};
struct LevelInfo { char pad[0x20]; S32 flags; char pad2[0x10]; };
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // HUD
extern GP(Pads) lbl_804055C4;
extern LevelInfo lbl_80399440[];        // level table
extern char lbl_8034C650[];
extern char lbl_8034C63C[];
extern F32 lbl_8034DF50[];
extern F32 lbl_8034DF54[];
extern F32 lbl_8034DF58[];
int fn_8003CD40(int);                   // pad: up pressed
int fn_8003CE3C(int);                   // pad: down pressed
int fn_8003CF38(int);
int fn_8003D034(int);
int fn_8003D1BC(int);
int fn_8003D130(int);
void fn_801C09A4(const char*, int, float, float);   // play sound
}

// Menu input: poll the controlling pad(s) and dispatch up/down/left/right/select/back.
extern "C" void fn_8004B858(Wd* w) {
    if (!w->Active()) return;
    int pads = 1;
    int id = F(int, F(char*, lbl_80404F64, 0x3a0), 0x4);
    if ((lbl_80399440[id].flags & 0x80) && id != 0x2a && F(int, lbl_80404EDC, 0xf0)) pads = 2;
    int shared = 1;
    if ((lbl_80399440[F(int, F(char*, lbl_80404F64, 0x3a0), 0x4)].flags & 0x80) && F(int, lbl_80404EDC, 0xf0)) shared = 2;
    for (int i = 0; i < pads; i++) {
        if (shared == 2 && F(int, lbl_80404EDC, 0xc0) != i) continue;
        void* c = lbl_804055C4->Connected(i) ? lbl_804055C4->Get(i) : 0;
        if (!c) continue;
        if (fn_8003CD40(i)) {
            fn_801C09A4(lbl_8034C650, 0, lbl_8034DF50[0], lbl_8034DF54[0]);
            w->Up();
        }
        if (fn_8003CE3C(i)) {
            fn_801C09A4(lbl_8034C63C, 0, lbl_8034DF50[0], lbl_8034DF58[0]);
            w->Down();
        }
        if (fn_8003CF38(i)) w->Left();
        if (fn_8003D034(i)) w->Right();
        if (fn_8003D1BC(i)) w->Select();
        if (fn_8003D130(i)) w->Back();
    }
}
