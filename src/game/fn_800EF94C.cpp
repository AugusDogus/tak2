#include "port/types.h"
#include "game/vtab.h"
extern "C" char lbl_8036A220[];
extern "C" F32 lbl_8040641C[2];
extern "C" int sprintf(char*, const char*, ...);   // out a1=4   sprintf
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
extern "C" GP(Text) CTextItem_ctor(void*);                  // text widget constructor
extern "C" void* Heap_New(unsigned);                  // new
struct Level { S32 f0; S32 cur; S32 f8, fc; S32 players; };
struct World { char pad[0x3a0]; GP(Level) level; };
extern "C" GP(World) gWorld;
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
    if (gWorld->level->players > 1)
        sprintf(buf, "Score: %d", (int)lbl_8040641C[kind]);
    else
        sprintf(buf, "Score: %d / %d", (int)lbl_8040641C[kind], extra);
    o->modal = 0;
    o->text = CTextItem_ctor(Heap_New(0x1ec));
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
