#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0,a2=1,f1=0.0 PPC_POKE=0x803C6B20=1,0x803C6B10=0x92600000,0x803C6B14=0x92610000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x803C6B28=1,0x80404F00=0,0x803C6B30=0x3fc00000,0x803D5278=0x3f800000,0x803C6B2c=1
// ppcdiff-run: PPC_ARGS=a1=0,a2=1,f1=0.1 PPC_POKE=0x803C6B20=1,0x803C6B10=0x92600000,0x803C6B14=0x92610000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x803C6B28=0,0x803C6B30=0x3fc00000,0x803D5278=0x3f800000,0x803C6B2c=0
// ppcdiff-run: PPC_ARGS=a1=0,a2=1,f1=0.1 PPC_POKE=0x803C6B20=1,0x803C6B10=0x92600000,0x803C6B14=0x92610000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x803C6B28=0,0x803C6B30=0,0x803D5278=0,0x803C6B2c=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0,a2=0,f1=0.5 PPC_POKE=0x803C6B20=1,0x803C6B10=0x92600000,0x803C6B14=0x92610000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x803C6B28=1,0x80404F00=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0,a2=1,f1=0.5 PPC_POKE=0x803C6B20=1,0x803C6B10=0x92600000,0x803C6B14=0x92610000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x803C6B28=0,0x9231004c=0x800
// ppcdiff-run: PPC_ARGS=a1=0 PPC_POKE=0x803C6B20=0
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Page {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void Draw();   // vtable +0x38
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void SetFrame(void*, int, int, int);   // vtable +0x68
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
    virtual void SetColor(float, float, float, float);   // vtable +0x2a0
};
struct Entry { GP(Page) p[2]; S32 x8, xc; S32 on; S32 used; S32 active; S32 flag; F32 timer; };
extern "C" {
extern Entry lbl_803C6B10[];
extern GP(char) lbl_80404EDC;              // HUD
extern S32 lbl_80404F00;
extern GP(void) lbl_80404ECC;
extern F32 lbl_803D5278[];            // frame time
extern char lbl_8034E8C0[];
extern char lbl_8034E8D4[];
void fn_8005241C(int, int);
void fn_801C09A4(const char*, int, float, float);   // play sound
}

static inline float Max(float a, float b) { if (a > b) return a; return b; }
// Update gauge entry i with level v (0..1): tint the fill, and while low and shown, blink with
// a sound at a rate depending on v.
extern "C" void fn_80052178(int i, int show, float v) {
    if (!lbl_803C6B10[i].on) return;
    if (lbl_803C6B10[i].active) {
        int z = lbl_80404F00;
        if (!z) {
            fn_8005241C(i, 0);
            lbl_803C6B10[i].active = z;
        }
    }
    if (F(int, F(char*, lbl_80404EDC, 0x54a0), 0x4c) & 0x800) {
        fn_8005241C(i, 1);
        return;
    }
    if (v == 0.0f) {
        lbl_803C6B10[i].p[0]->SetFrame(lbl_80404ECC, 0, 1, 1);
        lbl_803C6B10[i].p[1]->SetColor(0.0f, 1.0f, 1.0f, 1.0f);
    } else {
        lbl_803C6B10[i].p[0]->SetFrame(lbl_80404ECC, 0, 1, 1);
        lbl_803C6B10[i].p[1]->SetColor(0.0f, 1.0f - v, 1.0f, 1.0f);
        lbl_803C6B10[i].p[1]->Draw();
    }
    if (lbl_803C6B10[i].active) return;
    lbl_803C6B10[i].timer += lbl_803D5278[0];
    if (v < 0.25f && show) {
        if (lbl_803C6B10[i].timer > Max(v * 5.0f, 0.1f)) {
            fn_8005241C(i, lbl_803C6B10[i].flag);
            lbl_803C6B10[i].timer = 0.0f;
            if (lbl_803C6B10[i].flag) fn_801C09A4(lbl_8034E8C0, 0, 1.0f, 0.0f);
            else fn_801C09A4(lbl_8034E8D4, 0, 1.0f, 0.0f);
        }
    } else {
        fn_8005241C(i, 0);
    }
}
