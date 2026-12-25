#include "port/types.h"
#include "game/vtab.h"
extern "C" {
double fn_8018F6F8(const char*);   // atof
const char* fn_802D6284(const char*, ...);   // format into a static buffer
int fn_802D6458(const char*, const char*);   // strcmp
void fn_802D2A60(void*);
}
// Menu entry (vptr at +0x10). Slot n sits at vtable offset 8 + 8 * n.
struct Entry {
    char pad[0x10];
    virtual const char* Name();          // +0x08
    VS8(a)
    virtual Entry* Next();               // slot 9
    virtual void b0();
    virtual Entry* First();              // slot 11
    virtual void b1(); virtual void b2();
    virtual int Count();                 // slot 14
    VS8(c) VS8(d) VS7(e)
    virtual const char* Text(int i);     // slot 38
    VS8(f) VS4(g)
    virtual int IsSwitch();              // slot 51
    virtual void h0();
    virtual Entry* List();               // slot 53
    virtual Entry* Selected();           // slot 54
};
// Entry with a value range, named "DebugMenu" by its Name()
struct Slider : Entry {
    char pad14[0x458 - 0x14];
    F32 min, max;                        // +0x458
};
// Animation track (vptr at +0x2c).
struct Slot {
    char pad[0x2c];
    virtual void v0(); VS8(h) VS8(i) VS7(k)
    virtual void Select(int);            // slot 24
    VS7(j)
    virtual float Width();               // slot 32
};
// HUD widget (vptr at +0x198).
struct Wd {
    char pad[0x198];
    virtual void w0(); VS8(m) VS6(n)
    virtual void SetPos(float, float);   // slot 15
    VS8(o) VS8(p)
    virtual void SetColor(int, int, int, int);   // slot 32
    VS5(r)
    virtual void SetRect(float, float, float, float, float);   // slot 38
    VS8(t) VS2(u)
    virtual void SetFlags(int);          // slot 49
    VS1(v)
    virtual void Show();                 // slot 51
    VS1(x)
    virtual void Hide();                 // slot 53
    VS8(y) VS3(z)
    virtual float Height();              // slot 65
    VS8(cc) VS8(dd) VS8(ee) VS8(ff) VS4(gg)
    virtual void SetText(const char*);   // slot 102
};
// Debug menu page
struct Menu : Entry {
    char pad14[0xc0 - 0x14];
    S32 active;                          // +0x0c0
    char root[0x19c];                    // +0x0c4
    GP(Wd) back[18];                     // +0x260
    GP(Wd) bar[18];                      // +0x2a8
    GP(Wd) fill[18];                     // +0x2f0
    GP(Wd) text[18];                     // +0x338
    char cam[0x30];                      // +0x380
    GP(Slot) in[18];                     // +0x3b0
    GP(Slot) out[18];                    // +0x3f8
    char pad440[4];
    S32 shown;                           // +0x444
};

// Lays the entries of the list out over the 18 rows (back, bar, fill, text); every entry that has all widgets gets its
// name/value text, a highlight colour when it is the selected entry, and the bar width parsed from its text. Unused rows
// are hidden.
extern "C" void fn_802CAE30(Menu* o) {
    if (o->shown == 0) return;
    Entry* list = o->List();
    if (list) {
        Entry* it = list->First();
        int n = list->Count();
        int i;
        for (i = 0; i < n; i++) {
            if (o->back[i] && o->bar[i] && o->fill[i] && o->text[i]) {
                o->back[i]->Show();
                o->bar[i]->Show();
                o->text[i]->Show();
                if (it->Text(1))
                    o->text[i]->SetText(fn_802D6284("%s (%s)", it->Text(0), it->Text(1)));
                else
                    o->text[i]->SetText(it->Text(0));
                o->fill[i]->SetColor(0, 0, 0, 0x80);
                if (it == o->Selected()) {
                    if (it->IsSwitch()) o->out[i]->Select(0);
                    o->back[i]->SetColor(0x60, 0, 0, 0xc0);
                    o->bar[i]->SetColor(0x60, 0, 0, 0xc0);
                    if (o->active) {
                        o->back[i]->SetColor(0, 0, 0, 0xff);
                        o->bar[i]->SetColor(0, 0, 0, 0xff);
                        o->fill[i]->SetColor(0, 0, 0, 0xff);
                    }
                } else {
                    o->text[i]->SetColor(0xff, 0xff, 0xff, 0xff);
                    o->back[i]->SetColor(0, 0, 0xc0, 0);
                    o->bar[i]->SetColor(0, 0, 0xc0, 0x80);
                }
                o->bar[i]->SetRect(1.0f, 1.0f, 0.0f, 1.0f, o->out[i]->Width());
                if (it->Text(1)) {
                    if (fn_802D6458("DebugMenu", it->Name()) == 0) {
                        float lo = ((Slider*)it)->min;
                        float range = ((Slider*)it)->max - lo;
                        o->fill[i]->SetPos(((float)fn_8018F6F8(it->Text(1)) - lo) * 100.0f / range + 8.0f, o->fill[i]->Height());
                        o->fill[i]->SetFlags(-100);
                    } else {
                        o->fill[i]->SetPos((float)fn_8018F6F8(it->Text(1)) * 100.0f + 8.0f, o->fill[i]->Height());
                    }
                    o->fill[i]->Show();
                } else {
                    o->fill[i]->Hide();
                }
            }
            it = it->Next();
        }
        for (i = n; i < 18; i++) {
            if (o->back[i] && o->bar[i] && o->fill[i] && o->text[i]) {
                o->back[i]->Hide();
                o->bar[i]->Show();
                o->fill[i]->Hide();
                o->text[i]->Hide();
                o->bar[i]->SetColor(0, 0, 0, 0x40);
            }
        }
    }
    fn_802D2A60(o->root);
}
