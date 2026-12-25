#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct Page {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void Draw();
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
    virtual void SetPos(float, float);
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void SetScale(float, float);
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void SetColor(float, float, float, float);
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
    virtual void Show();
    virtual void s52();
    virtual void Hide();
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
    virtual void SetUV(float, float, float, float);
};
struct Pair {
    GP(Page) a; GP(Page) b;
    void Draw() { if (a) { a->Draw(); b->Draw(); } }
    void Show() { if (a) { a->Show(); b->Show(); } }
    void Hide() { if (a) { a->Hide(); b->Hide(); } }
};
struct LevelInfo { char pad[0x20]; S32 flags; char pad2[0x10]; };
struct Level { S32 f0; S32 id; int Id() { return id; } };
struct Globals {
    char p0[0x3a0]; GP(Level) level; char p3a4[0x38]; GP(char) players[2]; U32 count;
    char* Get(unsigned i) { return i < count ? players[i] : 0; }
    int World() { return level->id; }
};
extern "C" {
extern Pair lbl_803BF7E8[];
extern GP(char) lbl_80404EDC;              // HUD
extern GP(Globals) lbl_80404F64;              // game globals (+0x3a0 level state, +0x3dc players, +0x3e4 count)
extern LevelInfo lbl_80399440[];           // level table
extern S32 lbl_804050E8;
int fn_8010F17C(char*);
}

// Health/HUD bar for player i: fades in/out the two sprites by t and positions them.
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.25 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803BF7E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803BF7F4=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0,0x803BF7E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x10,0x80404EDC=0x92200000,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x10,0x80404EDC=0x92200000,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x92000400=0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=0
extern "C" void fn_800513F8(float t, int i) {
    char* hud = lbl_80404EDC;
    float aspect = 1.0f;
    int fl = lbl_80399440[lbl_80404F64->World()].flags;
    int wide = 0;
    if ((fl & 0x10) || (F(S32, hud, 0xf0) && (fl & 0x40))) wide = 1;
    if (wide) aspect = 2.0f;
    float x = 0.0f;
    if (i == 1) x = 240.0f;
    if (lbl_804050E8 || !fn_8010F17C(lbl_80404F64->Get(i))) {
        lbl_803BF7E8[i].Hide();
        lbl_803BF7E8[i].Draw();
        return;
    }
    lbl_803BF7E8[i].Show();
    if (lbl_803BF7E8[i].a && lbl_803BF7E8[i].b) {
        float y = x + 330.0f / aspect;
        lbl_803BF7E8[i].a->SetPos(580.0f, y);
        if (t > 0.5f) {
            float c = (t - 0.5f) * 2.0f;
            lbl_803BF7E8[i].b->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7E8[i].b->SetUV(0.0f, 0.0f, c, 1.0f);
            lbl_803BF7E8[i].b->SetScale(1.5f, 1.25f);
            lbl_803BF7E8[i].b->SetPos(3.0f / aspect + 600.0f - 22.0f, y + 3.0f / aspect);
        } else {
            float c = t * 2.0f;
            lbl_803BF7E8[i].b->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7E8[i].b->SetUV(0.0f, 0.0f, c, 1.0f);
            lbl_803BF7E8[i].b->SetScale(1.5f, 1.25f);
            lbl_803BF7E8[i].b->SetPos(3.0f / aspect + 600.0f - 22.0f, y + 3.0f / aspect - 1.0f);
        }
        lbl_803BF7E8[i].Draw();
    }
}
