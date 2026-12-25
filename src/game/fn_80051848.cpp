#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Page {
    char data[0x198];
    virtual void s0();
    virtual void SetFrame(void*, int, int, int, int);   // vtable +0x10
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
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void SetPos(float, float);   // vtable +0xa0
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void SetScale(float, float);   // vtable +0xc0
    virtual void s24();
    virtual void s25();
    virtual void SetDepth(float);   // vtable +0xd8
    virtual void SetAlign(float, float);   // vtable +0xe0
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
    virtual void SetLayer(int);   // vtable +0x190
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
struct Pair { GP(Page) a; GP(Page) b; };
struct LevelInfo { char pad[0x20]; S32 flags; char pad2[0x10]; };
extern "C" {
extern Pair lbl_803BF7E8[];
extern GP(void) lbl_80404EA4;              // HUD resource
extern GP(char) lbl_80404EDC;              // HUD
extern GP(char) lbl_80404F64;              // game globals
extern LevelInfo lbl_80399440[];        // level table
void* fn_801BB8D8(unsigned int);        // operator new
Page* fn_802D208C(void*);               // page ctor
}

// Create the two pages of HUD pair i (frame and fill) if they do not exist yet.
extern "C" void fn_80051848(int i) {
    char* hud = lbl_80404EDC;
    float aspect = 1.0f;
    int fl = lbl_80399440[F(int, F(char*, lbl_80404F64, 0x3a0), 0x4)].flags;
    int wide = 0;
    if ((fl & 0x10) || (F(int, hud, 0xf0) && (fl & 0x40))) wide = 1;
    if (wide) aspect = 2.0f;
    float x = 0.0f;   // never used; its constant sits before 0.5f in the retail pool
    if (!lbl_803BF7E8[i].a) {
        lbl_803BF7E8[i].a = fn_802D208C(fn_801BB8D8(0x19c));
        lbl_803BF7E8[i].a->SetFrame(lbl_80404EA4, 0, 0, 1, 1);
        lbl_803BF7E8[i].a->SetAlign(0.5f, 0.5f);
        lbl_803BF7E8[i].a->SetPos(580.0f, 330.0f / aspect);
        lbl_803BF7E8[i].a->SetLayer(0x1000);
        lbl_803BF7E8[i].a->SetScale(1.5f, 1.25f);
        lbl_803BF7E8[i].a->SetDepth(-90.0f);
        lbl_803BF7E8[i].a->Draw();
    }
    if (!lbl_803BF7E8[i].b) {
        lbl_803BF7E8[i].b = fn_802D208C(fn_801BB8D8(0x19c));
        lbl_803BF7E8[i].b->SetFrame(lbl_80404EA4, 1, 0, 1, 1);
        lbl_803BF7E8[i].b->SetAlign(0.5f, 0.5f);
        lbl_803BF7E8[i].b->SetPos(578.0f, 330.0f / aspect);
        lbl_803BF7E8[i].b->SetLayer(0xe00);
        lbl_803BF7E8[i].b->SetColor(1.0f, 0.0f, 1.0f, 1.0f);
        lbl_803BF7E8[i].b->SetScale(1.5f, 1.25f);
        lbl_803BF7E8[i].b->SetDepth(-90.0f);
        lbl_803BF7E8[i].b->Draw();
    }
}
