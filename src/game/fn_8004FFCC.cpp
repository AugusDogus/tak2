// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.5 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=1.0 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=1.5 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.5 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=1.0 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=1.5 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x10,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x10,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x40,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x40,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x40,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x40,0x922000f0=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.25 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=1
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=0 PPC_POKE=0x804050E8=0,0x803BF7B8=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803BF7B8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7d4=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7d8=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7dc=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7e0=0
// ppcdiff-run: PPC_ARGS=a1=1,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x803bf7e4=0
// ppcdiff-run: PPC_ARGS=a1=0,f1=0.75 PPC_RET=fn_8010F17C=1 PPC_POKE=0x804050E8=0,0x80404F64=0x92000000,0x920003e4=0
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
    virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s70();
    virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74(); virtual void s75();
    virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79(); virtual void s80();
    virtual void s81(); virtual void s82();
    virtual void SetUV(float, float, float, float);   // vtable +0x2a0
};
struct Rec {
    GP(Page) w[6];
    void Draw() { if (w[0]) { w[0]->Draw(); w[1]->Draw(); w[2]->Draw(); w[3]->Draw(); w[4]->Draw(); w[5]->Draw(); } }
    void Show() { if (w[0]) { w[0]->Show(); w[1]->Show(); w[2]->Show(); w[3]->Show(); w[4]->Show(); w[5]->Show(); } }
    void Hide() { if (w[0]) { w[0]->Hide(); w[1]->Hide(); w[2]->Hide(); w[3]->Hide(); w[4]->Hide(); w[5]->Hide(); } }
};
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
struct Level { S32 f0; S32 id; };
struct Globals {
    char p0[0x3a0]; GP(Level) level; char p3a4[0x38]; GP(char) players[2]; U32 count;
    char* Get(unsigned i) { return i < count ? players[i] : 0; }
    int World() { return level->id; }
};
struct Options { char p0[0xf0]; S32 split; };
extern "C" {
extern Rec lbl_803BF7B8[];
extern LevelInfo lbl_80399440[];         // level table
extern GP(Globals) lbl_80404F64;         // game globals
extern GP(Options) lbl_80404EDC;         // front-end state
extern S32 lbl_804050E8;
int fn_8010F17C(char*);
}

// Level-intro HUD (six sprites per player): hide when disabled, else show, fade by t and place.
extern "C" void fn_8004FFCC(float t, int i) {
    Options* o = lbl_80404EDC;
    float d = 1.0f;
    int fl = lbl_80399440[lbl_80404F64->World()].flags;
    int wide = 0;
    if ((fl & 0x10) || (o->split && (fl & 0x40))) wide = 1;
    if (wide) d = 2.0f;
    float x = 0.0f;
    if (i == 1) x = 240.0f;
    if (lbl_804050E8 || !fn_8010F17C(lbl_80404F64->Get(i))) {
        lbl_803BF7B8[i].Hide();
        lbl_803BF7B8[i].Draw();
        return;
    }
    lbl_803BF7B8[i].Show();
    if (lbl_803BF7B8[i].w[0] && lbl_803BF7B8[i].w[1] && lbl_803BF7B8[i].w[2] && lbl_803BF7B8[i].w[3] && lbl_803BF7B8[i].w[4] && lbl_803BF7B8[i].w[5]) {
        lbl_803BF7B8[i].w[0]->SetPos(600.0f, x + 330.0f / d);
        lbl_803BF7B8[i].w[5]->SetPos(599.0f, x + 330.0f / d - 135.0f / d);
        if (t > 0.5f) {
            float c = (t - 0.5f) * 2.0f;
            lbl_803BF7B8[i].w[1]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7B8[i].w[1]->SetUV(0.0f, 0.0f, 1.0f - c, 1.0f);
            lbl_803BF7B8[i].w[1]->SetScale(1.6f / d, 1.2f / d);
            lbl_803BF7B8[i].w[1]->SetPivot(0.906f, 0.781f);
            lbl_803BF7B8[i].w[1]->SetAngle(90.0f);
            lbl_803BF7B8[i].w[1]->SetPos(600.0f + 3.0f / d, x + 330.0f / d + 3.0f / d);
            lbl_803BF7B8[i].w[3]->Show();
            if (t >= 1.0f) lbl_803BF7B8[i].w[4]->Show();
            else lbl_803BF7B8[i].w[4]->Hide();
            lbl_803BF7B8[i].w[2]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7B8[i].w[2]->SetUV(1.0f - c, 0.0f, 1.0f, 1.0f);
            lbl_803BF7B8[i].w[2]->SetScale(1.6f / d, 1.2f / d);
            lbl_803BF7B8[i].w[2]->SetPivot(0.906f, 0.781f);
            lbl_803BF7B8[i].w[2]->SetAngle(90.0f);
            lbl_803BF7B8[i].w[2]->SetPos(600.0f + 3.0f / d, x + 330.0f / d + 3.0f / d);
        } else {
            float c = t * 2.0f;
            lbl_803BF7B8[i].w[2]->SetUV(1.0f, 0.0f, 1.0f, 1.0f);
            lbl_803BF7B8[i].w[2]->SetScale(1.6f / d, 1.2f / d);
            lbl_803BF7B8[i].w[2]->SetPivot(0.906f, 0.781f);
            lbl_803BF7B8[i].w[2]->SetAngle(90.0f);
            lbl_803BF7B8[i].w[2]->SetPos(600.0f + 3.0f / d, x + 330.0f / d + 3.0f / d);
            if (t == 0.5f) lbl_803BF7B8[i].w[3]->Show();
            else lbl_803BF7B8[i].w[3]->Hide();
            lbl_803BF7B8[i].w[4]->Hide();
            lbl_803BF7B8[i].w[1]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7B8[i].w[1]->SetUV(1.0f - c, 0.0f, 1.0f, 1.0f);
            lbl_803BF7B8[i].w[1]->SetScale(1.6f / d, 1.2f / d);
            lbl_803BF7B8[i].w[1]->SetPivot(0.906f, 0.781f);
            lbl_803BF7B8[i].w[1]->SetAngle(90.0f);
            lbl_803BF7B8[i].w[1]->SetPos(600.0f + 3.0f / d, x + 330.0f / d + 3.0f / d);
        }
        lbl_803BF7B8[i].Draw();
    }
}
