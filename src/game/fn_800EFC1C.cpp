// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x80406424=0x41200000,0x92000020=0x41200000,0x9200001c=0xbf000000
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=1,0x9200001c=0x3f000000,0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200010=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x9200001c=0x3e800000,0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200010=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x9200001c=0xbf000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x9200001c=0x4b800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=2,0x9200001c=0x4f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000014=3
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
extern "C" F32 lbl_803D5278[];           // frame time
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
// Per-frame update of a floating value label (see fn_800EF94C): when the table value changed a 0.5 s pulse
// starts; the text is rebuilt; during the pulse the colour is blended towards white by 2 * time left (each channel
// averaged with the amount, alpha reduced by it) and the height scale grows by the same amount; otherwise the
// plain colour and scale are set. The widget is refreshed.
extern "C" void fn_800EFC1C(Label* o)
{
    char buf[0x20];
    if (o->value != lbl_8040641C[o->kind]) {
        o->t = 0.5f;
        o->value = lbl_8040641C[o->kind];
    }
    if (lbl_80404F64->level->players > 1)
        fn_8018E650(buf, "Score: %d", (int)lbl_8040641C[o->kind]);
    else
        fn_8018E650(buf, "Score: %d / %d", (int)lbl_8040641C[o->kind], o->extra);
    if (!(o->t <= 0.0f)) {
        o->t -= lbl_803D5278[0];
        float g = o->t * 2.0f;
        float h = o->scale + g;
        U32 k = (U32)(g * 255.0f);
        U32 r = (o->colour >> 24) + k >> 1;
        U32 gr = (o->colour >> 16 & 0xff) + k >> 1;
        U32 b = (o->colour >> 8) + k >> 1;
        o->text->SetColour(r << 24 | gr << 16 | b << 8 | (0xff - k));
        o->text->SetScale(o->scale, h);
    } else {
        o->text->SetColour(o->colour);
        o->text->SetScale(o->scale, o->scale);
    }
    o->text->SetText(buf);
    o->text->Refresh();
}
