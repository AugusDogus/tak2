#include "port/types.h"
#include "game/vtab.h"
// HUD widget (vptr at +0x198), slot n at vtable offset 8 + 8 * n.
struct Wd {
    char pad[0x2c];
    F32 w, h;
    F32 scaleX, scaleY;
    char pad3c[0x198 - 0x3c];
    virtual void w0();
    virtual void Init(GP(void) tex, int, int, int, int);   // slot 1
    VS8(a) VS5(b)
    virtual void SetSize(float, float);  // slot 15
    VS3(c)
    virtual void SetPos(float, float);   // slot 19
    VS8(d) VS3(e)
    virtual void SetTint(float, float, float, float);   // slot 31
    virtual void SetColor(int, int, int, int);   // slot 32
    VS8(f)
    virtual void SetCorner(int, float, float);   // slot 41
    VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS4(p)
    virtual void SetTextH(float);        // slot 118
};
struct Sprite : Wd {};                   // 0x19c
struct Text : Wd { char pad19c[0x1ec - 0x19c]; };
// Animation track object (vptr at +0x2c).
struct Trk {
    char pad[0x2c];
    virtual void t0(); virtual void t1(); virtual void t2();
    virtual void Attach(F32*);           // slot 3
    VS6(u)
    virtual void Key2(float, float);     // slot 10
    virtual void Key3(float, float, float);   // slot 11
};
// Debug menu (vptr at +0x10).
struct MenuBase {
    char pad[0x10];
    virtual void m0(); VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS7(h)
    virtual void Layout();               // slot 64
};
struct Menu : MenuBase {
    char pad14[0xc4 - 0x14];
    char root[0x19c];                    // +0x0c4
    GP(Wd) back[18];                     // +0x260
    GP(Wd) bar[18];                      // +0x2a8
    GP(Wd) fill[18];                     // +0x2f0
    GP(Wd) text[18];                     // +0x338
    char cam[0x30];                      // +0x380
    GP(Trk) in[18];                      // +0x3b0
    GP(Trk) out[18];                     // +0x3f8
    char pad440[0x10];
    GP(void) tex;                        // +0x450
};
extern "C" {
void* Heap_New(unsigned);            // operator new
void fn_802D31F4(void*, int);
void CMenuItem_SetPos(void*, float, float);
Wd* CMenuItem_ctor(void*);                  // sprite ctor
Wd* CTextItem_ctor(void*);                  // text ctor
Trk* fn_802C68A4(void*);                 // animation ctor
void fn_802D2190(void*, void*);          // attach to parent
float sinf(float);                // sinf
void UiAnimator__SetHoldRange(void*, float, float, float);
void fn_802C6DA8(void*, float, float);
void UiAnimator__Restart(void*, int);
extern F32 lbl_80406F88;           // degrees -> radians
}
// Debug menu constructor part: builds the 18 rows (back sprite, bar, bar fill, text, two animation tracks) on the
// sine-shaped column layout, then sets up the camera animation and runs Layout.
extern "C" void fn_802CA66C(Menu* o)
{
    float gap = 2.0f;
    float h = 22.0f;
    float span = (gap + h) * 16.0f;
    float t = 0.0f;
    fn_802D31F4(o->root, 0xc000);
    float y = 0.0f;
    CMenuItem_SetPos(o->root, 30.0f, 30.0f);
    for (int i = 0; i < 18; i++) {
        float y1 = y + h;
        float a = sinf((y * 135.0f / span + 180.0f) * lbl_80406F88) * 35.0f;
        float b = sinf((y1 * 135.0f / span + 180.0f) * lbl_80406F88) * 35.0f;
        float m = a;
        if (!(m >= b)) m = b;
        if (!o->back[i]) o->back[i] = CMenuItem_ctor(Heap_New(0x19c));
        o->back[i]->Init(o->tex, 0, 0, 1, 1);
        o->back[i]->SetSize(47.0f, h);
        o->back[i]->SetPos(0.0f, y);
        o->back[i]->SetCorner(1, a, 0.0f);
        o->back[i]->SetCorner(2, b, 0.0f);
        o->back[i]->SetColor(0, 0, 0, 0);
        fn_802D2190(o->back[i], o->root);
        if (!o->bar[i]) o->bar[i] = CMenuItem_ctor(Heap_New(0x19c));
        o->bar[i]->Init(o->tex, 0, 0, 1, 1);
        o->bar[i]->SetSize(192.0f, o->back[i]->h);
        o->bar[i]->SetPos(o->back[i]->w + 2.0f, 0.0f);
        o->bar[i]->SetCorner(0, a, 0.0f);
        o->bar[i]->SetCorner(1, a * 3.0f, 0.0f);
        o->bar[i]->SetCorner(2, b * 3.0f, 0.0f);
        o->bar[i]->SetCorner(3, b, 0.0f);
        o->bar[i]->SetColor(0, 0, 0, 0x40);
        fn_802D2190(o->bar[i], o->back[i]);
        if (!o->fill[i]) o->fill[i] = CMenuItem_ctor(Heap_New(0x19c));
        o->fill[i]->Init(o->tex, 0, 0, 1, 1);
        o->fill[i]->SetSize(8.0f, h);
        o->fill[i]->SetPos(o->bar[i]->w + 2.0f, 0.0f);
        o->fill[i]->SetCorner(0, a * 3.0f, 0.0f);
        o->fill[i]->SetCorner(1, a * 3.0f, 0.0f);
        o->fill[i]->SetCorner(2, b * 3.0f, 0.0f);
        o->fill[i]->SetCorner(3, b * 3.0f, 0.0f);
        o->fill[i]->SetTint(0.0f, 0.0f, 0.0f, 1.0f);
        fn_802D2190(o->fill[i], o->bar[i]);
        if (!o->text[i]) o->text[i] = CTextItem_ctor(Heap_New(0x1ec));
        o->text[i]->SetPos(m + 2.0f, 0.0f);
        o->text[i]->SetTextH(o->bar[i]->h);
        fn_802D2190(o->text[i], o->bar[i]);
        y = y + o->back[i]->h + 2.0f;
        if (!o->in[i]) o->in[i] = fn_802C68A4(Heap_New(0x30));
        o->in[i]->Attach(&o->back[i]->scaleY);
        o->in[i]->Key2(t, 0.0f);
        o->in[i]->Key2(t + 0.1f, 1.0f);
        if (!o->out[i]) o->out[i] = fn_802C68A4(Heap_New(0x30));
        o->out[i]->Key3(0.0f, 0.2f, 1.0f);
        o->out[i]->Key2(0.4f, 0.0f);
        t += 0.025f;
    }
    UiAnimator__SetHoldRange(o->cam, 0.0f, 0.3f, 128.0f);
    UiAnimator__SetHoldRange(o->cam, 0.4f, 0.7f, 255.0f);
    fn_802C6DA8(o->cam, 0.8f, 128.0f);
    UiAnimator__Restart(o->cam, 1);
    o->Layout();
}
