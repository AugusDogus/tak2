#include "port/types.h"
struct Page {                            // sprite widget
    char data[0x198];
    virtual void s0();
    virtual void SetFrame(void*, int, int, int, int);   // vtable +0x10
    virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void Draw();   // vtable +0x38
    virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18();
    virtual void SetPos(float, float);   // vtable +0xa0
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetScale(float, float);   // vtable +0xc0
    virtual void SetPivot(float, float);   // vtable +0xc8
    virtual void SetAngle(float);   // vtable +0xd0
    virtual void s26();
    virtual void SetAlign(float, float);   // vtable +0xe0
    virtual void s28(); virtual void s29(); virtual void s30();
    virtual void SetColor(float, float, float, float);   // vtable +0x100
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36();
    virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46();
    virtual void s47(); virtual void s48();
    virtual void SetLayer(int);   // vtable +0x190
    virtual void s50();
    virtual void Show();   // vtable +0x1a0
    virtual void s52();
    virtual void Hide();   // vtable +0x1b0
    virtual void s54(); virtual void s55(); virtual void s56();
    virtual void Update();   // vtable +0x1d0
    virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61(); virtual void s62();
    virtual void s63(); virtual void s64();
    virtual float Width();   // vtable +0x210
};
struct Entry { GP(Page) p[2]; F32 width; S32 xc; S32 on; S32 used; S32 active; S32 flag; F32 timer; };
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
struct Level { S32 f0; S32 id; };
struct Globals { char p0[0x3a0]; GP(Level) level; };
struct Options { char p0[0xf0]; S32 split; };
extern "C" {
extern Entry lbl_803C6B10[];
extern LevelInfo gLevels[];         // level table
extern GP(Globals) gWorld;         // game globals
extern GP(Options) gGame;         // front-end state
extern GP(void) lbl_80404EA0;            // texture bank
extern S32 lbl_80404ECC[2];              // widget ids
extern S32 lbl_80404F00;
void* Heap_New(int);                  // new
Page* CMenuItem_ctor(void*);                // Page constructor
void fn_8005241C(int, int);
}
static inline int Has(U32 f, U32 m) { return f & m; }
static inline int TwoViews(Globals* g, Options* o) {
    int r = 0;
    U32 f = gLevels[g->level->id].flags;
    if ((f & 0x10) || (o->split && (f & 0x40))) r = 1;
    return r;
}
static inline int SplitLevel(Globals* g) {
    int r = 0;
    U32 f = gLevels[g->level->id].flags;
    if (Has(f, 0x20) || Has(f, 0x2000)) r = 1;
    return r;
}

// Build the two HUD sprites of gauge entry i (positions depend on the level's flags), or clear
// the entry's state when disabled or in level 0x1c.
extern "C" void fn_80051CB0(int i, int enable) {
    if (enable && gWorld->level->id != 0x1c) {
        for (int j = 0; j < 2; j++) {
            lbl_803C6B10[i].p[j] = CMenuItem_ctor(Heap_New(0x19c));
            lbl_803C6B10[i].p[j]->SetFrame(lbl_80404EA0, lbl_80404ECC[j], 0, 1, 1);
            lbl_803C6B10[i].p[j]->SetAlign(0.5f, 0.5f);
            lbl_803C6B10[i].p[j]->SetColor(1.0f, 1.0f, 1.0f, 0.7f);
            lbl_803C6B10[i].p[j]->SetScale(0.7f, 0.7f);
            lbl_803C6B10[i].p[j]->Update();
            lbl_803C6B10[i].p[j]->SetLayer(0x1100 + j * 0x100);
            float x, y;
            if (i == 0) {
                x = 58.0f;
                y = 80.0f;
                if (TwoViews(gWorld, gGame) && SplitLevel(gWorld) && !(gLevels[gWorld->level->id].flags & 0x2000)) y += 5.0f;
            } else if (SplitLevel(gWorld) && !(gLevels[gWorld->level->id].flags & 0x2000)) {
                x = 58.0f;
                y = 320.0f;
            } else {
                x = 582.0f;
                y = 85.0f;
            }
            if (gLevels[gWorld->level->id].flags & 0x80) y += 30.0f;
            lbl_803C6B10[i].p[j]->SetPos(x, y);
            lbl_803C6B10[i].p[j]->Draw();
            lbl_803C6B10[i].width = lbl_803C6B10[i].p[j]->Width();
        }
        lbl_803C6B10[i].used = 1;
        lbl_803C6B10[i].on = 1;
        lbl_803C6B10[i].timer = 0.0f;
        lbl_803C6B10[i].flag = 1;
        if (lbl_80404F00) {
            lbl_803C6B10[i].active = 1;
            fn_8005241C(i, 1);
        }
    } else {
        lbl_803C6B10[i].used = 0;
        lbl_803C6B10[i].on = 0;
    }
}
