// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a2=1
// ppcdiff-run: --sane PPC_ARGS=a2=3,a3=-20,a4=100
// ppcdiff-run: --sane PPC_ARGS=a2=0
#include "port/types.h"
#include "game/vtab.h"
extern "C" F32 lbl_8040641C[2];          // scores by player
extern "C" int fn_8018E650(char*, const char*, ...);   // out a1=4   sprintf
struct Text {
    char pad[0x198];
    VS6(a)
    virtual void Refresh();                              // 6
    VS5(b)
    virtual void SetImage(int id, int a, int b, int c);  // 12
    VS6(c)
    virtual void SetPos(float x, float y);               // 19
    VS3(d)
    virtual void SetScale(float x, float y);             // 23
    VS3(e)
    virtual void SetAnchor(float x, float y);            // 27
    VS5(f)
    virtual void SetColour(U32 c);                       // 33
    VS8(g) VS8(h) VS2(i)
    virtual void Update();                               // 52
    VS8(j)
    virtual void Init(int a, int b, int c, int d);       // 61
    VS8(k) VS8(l) VS8(m) VS8(n) VS8(o)
    virtual void SetText(const char* s);                 // 102
};
extern "C" char lbl_8036A1F8[];          // vtable
extern "C" char lbl_8034E610[];          // "%d"
extern "C" GP(Text) fn_802D6D08(void*);                  // text widget constructor
extern "C" void* fn_801BB8D8(unsigned);                  // new
struct Label {
    S32 modal, slot, f8;
    GP(char) vt;
    S32 f10, x, y, f1c;
    GP(Text) text;
    S32 kind;
    F32 t, value, scale;
    U32 colour;
};
extern "C" int fn_800EDED0(Label*);
// Constructor of a value label with an icon gap (sibling of fn_800EF94C): a centred text widget showing the table
// value of `kind`, placed 37 to the right of x, with the given colour and scale. Returns o.
extern "C" Label* fn_800EF2BC(Label* o, int kind, int x, int y, float scale, U32 colour)
{
    char buf[0x20];
    o->f8 = 0;
    o->modal = 0;
    o->vt = lbl_8036A1F8;
    fn_8018E650(buf, lbl_8034E610, (int)lbl_8040641C[kind]);
    o->modal = 0;
    o->text = fn_802D6D08(fn_801BB8D8(0x1ec));
    o->text->Init(1, 0xff, 2, 2);
    o->text->SetColour(colour);
    o->text->SetScale(scale, scale);
    o->text->SetAnchor(0.5f, 0.5f);
    o->text->SetPos((float)x + 32.0f + 5.0f, (float)y);
    o->text->SetText(buf);
    o->text->Refresh();
    o->x = x;
    o->y = y;
    o->kind = kind;
    fn_800EDED0(o);
    o->t = 0.0f;
    o->value = lbl_8040641C[o->kind];
    o->colour = colour;
    o->scale = scale;
    return o;
}
