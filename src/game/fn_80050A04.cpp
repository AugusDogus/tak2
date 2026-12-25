// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_ARGS=a1=0 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x0,0x80404EDC=0x92200000,0x922000f0=0x0,0x803bf7b8=0x0,0x803bf7bc=0x0,0x803bf7c0=0x0,0x803bf7c4=0x0,0x803bf7c8=0x0,0x803bf7cc=0x0
// ppcdiff-run: PPC_ARGS=a1=1 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x10,0x80404EDC=0x92200000,0x922000f0=0x0,0x803bf7d0=0x0,0x803bf7d4=0x0,0x803bf7d8=0x0,0x803bf7dc=0x0,0x803bf7e0=0x0,0x803bf7e4=0x0
// ppcdiff-run: PPC_ARGS=a1=0 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=0x1,0x803bf7b8=0x0,0x803bf7bc=0x0,0x803bf7c0=0x0,0x803bf7c4=0x0,0x803bf7c8=0x0,0x803bf7cc=0x0
// ppcdiff-run: PPC_ARGS=a1=1 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=0x0,0x803bf7d0=0x0,0x803bf7d4=0x0,0x803bf7d8=0x0,0x803bf7dc=0x0,0x803bf7e0=0x0,0x803bf7e4=0x0
// ppcdiff-run: PPC_ARGS=a1=0 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x0,0x80404EDC=0x92200000,0x922000f0=0x1,0x803bf7b8=0x92700000,0x803bf7bc=0x92701000,0x803bf7c0=0x92702000,0x803bf7c4=0x92703000,0x803bf7c8=0x92704000,0x803bf7cc=0x92705000
// ppcdiff-run: PPC_ARGS=a1=1 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x0,0x80404EDC=0x92200000,0x922000f0=0x0,0x803bf7d0=0x0,0x803bf7d4=0x0,0x803bf7d8=0x92702000,0x803bf7dc=0x92703000,0x803bf7e0=0x92704000,0x803bf7e4=0x0
// ppcdiff-run: PPC_ARGS=a1=0 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x10,0x80404EDC=0x92200000,0x922000f0=0x0,0x803bf7b8=0x0,0x803bf7bc=0x0,0x803bf7c0=0x92702000,0x803bf7c4=0x92703000,0x803bf7c8=0x0,0x803bf7cc=0x0
// ppcdiff-run: PPC_ARGS=a1=1 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=0x1,0x803bf7d0=0x0,0x803bf7d4=0x92701000,0x803bf7d8=0x92702000,0x803bf7dc=0x0,0x803bf7e0=0x92704000,0x803bf7e4=0x0
// ppcdiff-run: PPC_ARGS=a1=0 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x40,0x80404EDC=0x92200000,0x922000f0=0x0,0x803bf7b8=0x92700000,0x803bf7bc=0x0,0x803bf7c0=0x0,0x803bf7c4=0x92703000,0x803bf7c8=0x0,0x803bf7cc=0x0
// ppcdiff-run: PPC_ARGS=a1=1 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x0,0x80404EDC=0x92200000,0x922000f0=0x1,0x803bf7d0=0x92700000,0x803bf7d4=0x92701000,0x803bf7d8=0x0,0x803bf7dc=0x92703000,0x803bf7e0=0x92704000,0x803bf7e4=0x92705000
// ppcdiff-run: PPC_ARGS=a1=0 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x0,0x80404EDC=0x92200000,0x922000f0=0x0,0x803bf7b8=0x0,0x803bf7bc=0x92701000,0x803bf7c0=0x92702000,0x803bf7c4=0x92703000,0x803bf7c8=0x92704000,0x803bf7cc=0x0
// ppcdiff-run: PPC_ARGS=a1=1 PPC_RET=fn_802D208C=0x92600000 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x0,0x80399460=0x10,0x80404EDC=0x92200000,0x922000f0=0x0,0x803bf7d0=0x0,0x803bf7d4=0x0,0x803bf7d8=0x0,0x803bf7dc=0x0,0x803bf7e0=0x0,0x803bf7e4=0x92705000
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
    virtual void Hide();   // vtable +0x1a0
    virtual void s52();
    virtual void Show();   // vtable +0x1b0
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
struct Rec { GP(Page) w[6]; };
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
struct Level { S32 f0; S32 id; };
struct Globals { char p0[0x3a0]; GP(Level) level; };
struct Options { char p0[0xf0]; S32 split; };
extern "C" {
extern Rec lbl_803BF7B8[];
extern LevelInfo lbl_80399440[];         // level table
extern GP(Globals) lbl_80404F64;         // game globals
extern GP(Options) lbl_80404EDC;         // front-end state
extern GP(void) lbl_80404EA4;            // texture bank
void* fn_801BB8D8(int);                  // new
Page* fn_802D208C(void*);                // Page constructor
}

// Create the six HUD sprites of record i (those not yet built) and lay them out.
extern "C" void fn_80050A04(int i) {
    Options* o = lbl_80404EDC;
    float d = 1.0f;
    int fl = lbl_80399440[lbl_80404F64->level->id].flags;
    int wide = 0;
    if ((fl & 0x10) || (o->split && (fl & 0x40))) wide = 1;
    if (wide) d = 2.0f;
    float x = 0.0f;
    if (i == 1) x = 240.0f;
    if (!lbl_803BF7B8[i].w[0]) {
        lbl_803BF7B8[i].w[0] = fn_802D208C(fn_801BB8D8(0x19c));
        lbl_803BF7B8[i].w[0]->SetFrame(lbl_80404EA4, 0, 0, 1, 1);
        lbl_803BF7B8[i].w[0]->SetAlign(0.5f, 0.5f);
        lbl_803BF7B8[i].w[0]->SetPos(600.0f, 330.0f / d);
        lbl_803BF7B8[i].w[0]->SetLayer(0x1000);
        lbl_803BF7B8[i].w[0]->SetScale(1.6f / d, 1.2f / d);
        lbl_803BF7B8[i].w[0]->SetAngle(90.0f);
        lbl_803BF7B8[i].w[0]->Draw();
    }
    if (!lbl_803BF7B8[i].w[1]) {
        lbl_803BF7B8[i].w[1] = fn_802D208C(fn_801BB8D8(0x19c));
        lbl_803BF7B8[i].w[1]->SetFrame(lbl_80404EA4, 1, 0, 1, 1);
        lbl_803BF7B8[i].w[1]->SetAlign(0.5f, 0.5f);
        lbl_803BF7B8[i].w[1]->SetPos(600.0f, 330.0f / d);
        lbl_803BF7B8[i].w[1]->SetLayer(0xe00);
        lbl_803BF7B8[i].w[1]->SetUV(0.0f, 1.0f, 1.0f, 1.0f);
        lbl_803BF7B8[i].w[1]->SetScale(1.6f / d, 1.2f / d);
        lbl_803BF7B8[i].w[1]->SetAngle(90.0f);
        lbl_803BF7B8[i].w[1]->Draw();
    }
    if (!lbl_803BF7B8[i].w[2]) {
        lbl_803BF7B8[i].w[2] = fn_802D208C(fn_801BB8D8(0x19c));
        lbl_803BF7B8[i].w[2]->SetFrame(lbl_80404EA4, 2, 0, 1, 1);
        lbl_803BF7B8[i].w[2]->SetAlign(0.5f, 0.5f);
        lbl_803BF7B8[i].w[2]->SetPos(600.0f, 330.0f / d);
        lbl_803BF7B8[i].w[2]->SetLayer(0xf00);
        lbl_803BF7B8[i].w[2]->SetUV(0.0f, 1.0f, 1.0f, 1.0f);
        lbl_803BF7B8[i].w[2]->SetScale(1.6f / d, 1.2f / d);
        lbl_803BF7B8[i].w[2]->SetAngle(90.0f);
        lbl_803BF7B8[i].w[2]->Draw();
    }
    if (!lbl_803BF7B8[i].w[5]) {
        lbl_803BF7B8[i].w[5] = fn_802D208C(fn_801BB8D8(0x19c));
        lbl_803BF7B8[i].w[5]->SetFrame(lbl_80404EA4, 5, 0, 1, 1);
        lbl_803BF7B8[i].w[5]->SetAlign(0.5f, 0.5f);
        lbl_803BF7B8[i].w[5]->SetPos(599.0f, 330.0f / d - 135.0f / d);
        lbl_803BF7B8[i].w[5]->SetLayer(0x1000);
        lbl_803BF7B8[i].w[5]->SetScale(1.1f / d, 1.1f / d);
        lbl_803BF7B8[i].w[5]->Draw();
    }
    if (!lbl_803BF7B8[i].w[3]) {
        lbl_803BF7B8[i].w[3] = fn_802D208C(fn_801BB8D8(0x19c));
        lbl_803BF7B8[i].w[3]->SetFrame(lbl_80404EA4, 4, 0, 1, 1);
        lbl_803BF7B8[i].w[3]->SetAlign(0.5f, 0.5f);
        lbl_803BF7B8[i].w[3]->SetPos(595.0f - 13.0f / d, x + 330.0f / d - 135.0f / d);
        lbl_803BF7B8[i].w[3]->SetLayer(0xe00);
        lbl_803BF7B8[i].w[3]->SetUV(0.0f, 0.0f, 1.0f, 1.0f);
        lbl_803BF7B8[i].w[3]->SetScale(0.8f / d, 0.80000007f / d);
        lbl_803BF7B8[i].w[3]->Draw();
    }
    if (!lbl_803BF7B8[i].w[4]) {
        lbl_803BF7B8[i].w[4] = fn_802D208C(fn_801BB8D8(0x19c));
        lbl_803BF7B8[i].w[4]->SetFrame(lbl_80404EA4, 4, 0, 1, 1);
        lbl_803BF7B8[i].w[4]->SetAlign(0.5f, 0.5f);
        lbl_803BF7B8[i].w[4]->SetPos(604.0f + 11.0f / d, x + 330.0f / d - 135.0f / d - 1.0f);
        lbl_803BF7B8[i].w[4]->SetLayer(0xf00);
        lbl_803BF7B8[i].w[4]->SetUV(0.0f, 0.0f, 1.0f, 1.0f);
        lbl_803BF7B8[i].w[4]->SetScale(0.8f / d, 0.80000007f / d);
        lbl_803BF7B8[i].w[4]->Draw();
    }
}
