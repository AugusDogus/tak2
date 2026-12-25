// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200010=2
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200010=1
// ppcdiff-run: --sane PPC_ARGS=a2=0
#include "port/types.h"
#include "game/vtab.h"
extern "C" char lbl_8036A220[];
extern "C" F32 lbl_8040641C[2];
extern "C" int fn_8018E650(char*, const char*, ...);   // out a1=4   sprintf
struct Text {
    char pad[0x198];
    VS6(a)
    virtual void Refresh();                              // 6
    VS8(b) VS4(c)
    virtual void SetPos(float x, float y);               // 19
    VS3(d)
    virtual void SetScale(float x, float y);             // 23
    VS3(e)
    virtual void SetAnchor(float x, float y);            // 27
    VS5(f)
    virtual void SetColour(U32 c);                       // 33
    VS8(g) VS8(h) VS8(i) VS3(j)
    virtual void Init(int a, int b, int c, int d);       // 61
    VS8(k) VS8(l) VS8(m) VS8(n) VS8(o)
    virtual void SetText(const char* s);                 // 102
};
extern "C" GP(Text) fn_802D6D08(void*);                  // text widget constructor
extern "C" void* fn_801BB8D8(unsigned);                  // new
struct Level { S32 f0; S32 cur; S32 f8, fc; S32 players; };
struct World { char pad[0x3a0]; GP(Level) level; };
extern "C" GP(World) lbl_80404F64;
struct Label {
    S32 modal, slot, f8;
    GP(char) vt;
    GP(Text) text;
    S32 kind, extra;
    F32 t, value, scale;
    U32 colour;
};
extern "C" void fn_800EDED0(Label*);
extern "C" Label* fn_800EF94C(Label* o, int kind, int x, int y, float scale, U32 colour, int extra)
{
    char buf[0x20];
    o->f8 = 0;
    o->modal = 0;
    o->vt = lbl_8036A220;
    if (lbl_80404F64->level->players > 1)
        fn_8018E650(buf, "Score: %d", (int)lbl_8040641C[kind]);
    else
        fn_8018E650(buf, "Score: %d / %d", (int)lbl_8040641C[kind], extra);
    o->modal = 0;
    o->text = fn_802D6D08(fn_801BB8D8(0x1ec));
    o->text->Init(1, 0xff, 2, 2);
    o->text->SetColour(colour);
    o->text->SetScale(scale, scale);
    o->text->SetAnchor(0.0f, 0.5f);
    o->text->SetPos((float)x, (float)y);
    o->text->SetText(buf);
    o->text->Refresh();
    fn_800EDED0(o);
    o->kind = kind;
    o->extra = extra;
    o->t = 0.0f;
    o->value = lbl_8040641C[kind];
    o->colour = colour;
    o->scale = scale;
    return o;
}
