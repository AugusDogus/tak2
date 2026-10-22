// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=4
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/widget.h"
extern "C" {
extern char lbl_803A15E8[];              // HUD slot records (0xc8 bytes each)
extern char* lbl_804050EC;               // current HUD slot
extern void* lbl_80406428;               // sprite texture
extern void* lbl_80406424;               // sprite texture for the list background
extern char lbl_803A1518[];              // list item placement table (16 bytes each)
extern char lbl_8034E098[];
extern F32 lbl_8035EB04[], lbl_8035EB08[], lbl_8035EB0C[], lbl_8035EB10[], lbl_8035EB14[], lbl_8035EB18[], lbl_8035EB1C[], lbl_8035EB20[];
extern F32 lbl_8035EB24[], lbl_8035EB28[], lbl_8035EB2C[], lbl_8035EB30[], lbl_8035EB34[], lbl_8035EB40[];
extern char* lbl_80404F64;
void* fn_801BB8D8(int);                  // new
Widget* fn_802D6D08(void*);              // text widget ctor
Widget* fn_802D208C(void*);              // sprite widget ctor
float fn_802D2388();                     // screen width
float fn_802D23D4();                     // screen height
int fn_800F1EFC();
int fn_80190D44(const char*, const char*);   // strcmp
}
// HUD widget with two more virtual slots (+0x3e0, +0x3e8 sets a fade value).
struct Wid : Widget { virtual void s123(); virtual void SetFade(float); };

static inline Wid* NewText() { return (Wid*)fn_802D6D08(fn_801BB8D8(0x1ec)); }
static inline Wid* NewSprite() { return (Wid*)fn_802D208C(fn_801BB8D8(0x19c)); }
static inline void Gold(Wid* t) { t->SetColor(0xd9, 0xaa, 0x6d, 0xff); }
struct WidD { char data[0x198]; virtual ~WidD(); };
static inline void Del(Wid* w) { delete (WidD*)w; }

// Build the HUD widgets of slot idx (+0xc8 records): either the title/hint set (background sprite plus up to four text lines, widgets
// at +0xbc, +0xac/+0xc0, +0xb0/+0xc4, +0xb4) or, when the record already has its background, the list set (sprite at +0xb8 and one
// text widget per used entry of the 13 item triples at +0, entry text at +4, widget at +8). Returns 1 when something was built.
extern "C" int fn_800F1FC8(int idx) {
    char* g = lbl_803A15E8 + idx * 0xc8;
    int built = F(int, g, 0xbc);
    lbl_804050EC = g;
    if (built == 0) {
        Wid* s = NewSprite();
        F(Wid*, g, 0xbc) = s;
        s->Init(lbl_80406428, 0, 0, 1, 1);
        s->SetScale(lbl_8035EB04[0], lbl_8035EB04[0]);
        {
            float k = lbl_8035EB04[0];
            float x = fn_802D2388() * k;
            s->SetPos(x, fn_802D23D4() * k);
        }
        s->SetFlags(0x1500);
        s->SetSize(lbl_8035EB08[0], lbl_8035EB0C[0]);
        s->Refresh();
        char* h = lbl_804050EC;
        float k0 = lbl_8035EB04[0];
        if (F(int, h, 0xa4)) {
            Wid* s2 = NewSprite();
            F(Wid*, h, 0xac) = s2;
            s2->Init(lbl_80406428, 1, 0, 1, 1);
            s2->SetScale(k0, k0);
            s2->SetPos(lbl_8035EB10[0], lbl_8035EB14[0]);
            s2->SetFlags(0x3000);
            s2->SetSize(lbl_8035EB18[0], lbl_8035EB18[0]);
            s2->Refresh();
            Wid* t = NewText();
            F(Wid*, lbl_804050EC, 0xc0) = t;
            Gold(t);
            t->SetSize(lbl_8035EB1C[0], lbl_8035EB1C[0]);
            t->SetScale(lbl_8035EB20[0], k0);
            t->SetPos(lbl_8035EB24[0], lbl_8035EB14[0]);
            t->SetFlags(0x3000);
            t->SetFade(lbl_8035EB20[0]);
            t->SetText(F(char*, lbl_804050EC, 0xa4));
            t->Refresh();
        }
        h = lbl_804050EC;
        if (F(int, h, 0xa8)) {
            Wid* s3 = NewSprite();
            F(Wid*, h, 0xb0) = s3;
            s3->Init(lbl_80406428, 2, 0, 1, 1);
            s3->SetScale(k0, k0);
            s3->SetPos(lbl_8035EB10[0], lbl_8035EB28[0]);
            s3->SetFlags(0x3000);
            s3->SetSize(lbl_8035EB18[0], lbl_8035EB18[0]);
            s3->Refresh();
            Wid* t = NewText();
            F(Wid*, lbl_804050EC, 0xc4) = t;
            Gold(t);
            t->SetSize(lbl_8035EB1C[0], lbl_8035EB1C[0]);
            t->SetScale(lbl_8035EB20[0], k0);
            t->SetPos(lbl_8035EB24[0], lbl_8035EB28[0]);
            t->SetFlags(0x3000);
            t->SetFade(lbl_8035EB20[0]);
            t->SetText(F(char*, lbl_804050EC, 0xa8));
            t->Refresh();
        }
        h = lbl_804050EC;
        if (F(int, h, 0x9c) && F(int, F(char*, lbl_80404F64, 0x3a0), 0x10) == 1) {
            Wid* t = NewText();
            F(Wid*, h, 0xb4) = t;
            Gold(t);
            t->SetSize(lbl_8035EB18[0], lbl_8035EB18[0]);
            t->SetScale(k0, k0);
            {
                float x = fn_802D2388() * k0;
                t->SetPos(x, fn_802D23D4() * lbl_8035EB2C[0]);
            }
            t->SetFlags(0x3000);
            t->SetFade(k0);
            t->SetText(F(char*, lbl_804050EC, 0x9c));
            t->Refresh();
            return 1;
        }
        if (F(int, h, 0xa0)) {
            Wid* t = NewText();
            F(Wid*, h, 0xb4) = t;
            Gold(t);
            t->SetSize(lbl_8035EB18[0], lbl_8035EB18[0]);
            t->SetScale(lbl_8035EB04[0], lbl_8035EB04[0]);
            {
                float k = lbl_8035EB04[0];
                float x = fn_802D2388() * k;
                t->SetPos(x, fn_802D23D4() * lbl_8035EB2C[0]);
            }
            t->SetFlags(0x3000);
            t->SetFade(lbl_8035EB04[0]);
            t->SetText(F(char*, lbl_804050EC, 0xa0));
            t->Refresh();
            return 1;
        }
    }
    {
        char* h = lbl_804050EC;
        Wid* w = F(Wid*, h, 0xb4);
        if (w) { Del(w); F(Wid*, lbl_804050EC, 0xb4) = 0; }
        h = lbl_804050EC;
        w = F(Wid*, h, 0xac);
        if (w) {
            Del(w);
            h = lbl_804050EC;
            Wid* w2 = F(Wid*, h, 0xc0);
            F(Wid*, h, 0xac) = 0;
            if (w2) Del(w2);
        }
        h = lbl_804050EC;
        w = F(Wid*, h, 0xb0);
        if (w) {
            Del(w);
            h = lbl_804050EC;
            Wid* w2 = F(Wid*, h, 0xc4);
            F(Wid*, h, 0xb0) = 0;
            if (w2) Del(w2);
        }
    }
    char* h = lbl_804050EC;
    if (F(int, h, 0xb8) != 0) return 0;
    Wid* s = NewSprite();
    F(Wid*, h, 0xb8) = s;
    void* tex = lbl_80406424;
    s->Init(tex, fn_800F1EFC(), 0, 1, 1);
    s->SetScale(lbl_8035EB04[0], lbl_8035EB04[0]);
    {
        float k = lbl_8035EB04[0];
        float x = fn_802D2388() * k;
        s->SetPos(x, fn_802D23D4() * k);
    }
    s->SetFlags(0x2000);
    s->SetSize(lbl_8035EB30[0], lbl_8035EB30[0]);
    s->Refresh();
    float off = lbl_8035EB40[0];
    int ofs = 0;
    for (int i = 0; i <= 12; i++, ofs += 0x10) {
        char* hh = lbl_804050EC;
        if (F(int, hh, i * 12) == 0) continue;
        Wid* t = NewText();
        F(Wid*, hh, 8 + i * 12) = t;
        Gold(F(Wid*, lbl_804050EC, 8 + i * 12));
        F(Wid*, lbl_804050EC, 8 + i * 12)->SetSize(lbl_8035EB34[0], lbl_8035EB34[0]);
        char* tb = lbl_803A1518;
        F(Wid*, lbl_804050EC, 8 + i * 12)->SetScale(F(float, tb, 8 + ofs), F(float, tb, 0xc + ofs));
        {
            Wid* w = F(Wid*, lbl_804050EC, 8 + i * 12);
            float x = (float)F(int, tb, ofs) + fn_802D2388() * lbl_8035EB04[0] * 1.0f;
            float y = fn_802D23D4() * lbl_8035EB04[0] + (float)F(int, tb, 4 + ofs);
            w->SetPos(x, y);
        }
        F(Wid*, lbl_804050EC, 8 + i * 12)->SetFlags(0x3000);
        F(Wid*, lbl_804050EC, 8 + i * 12)->SetFade(lbl_8035EB18[0]);
        F(Wid*, lbl_804050EC, 8 + i * 12)->SetText(F(char*, lbl_804050EC, 4 + i * 12));
        F(Wid*, lbl_804050EC, 8 + i * 12)->Refresh();
        char* txt = F(char*, lbl_804050EC, 4 + i * 12);
        if (txt && fn_80190D44(txt, lbl_8034E098) == 0) {
            F(Wid*, lbl_804050EC, 8 + i * 12)->SetScale(lbl_8035EB20[0], F(float, tb, 0xc + ofs));
            Wid* w = F(Wid*, lbl_804050EC, 8 + i * 12);
            float x = (float)F(int, tb, ofs) + off + fn_802D2388() * lbl_8035EB04[0];
            float y = fn_802D23D4() * lbl_8035EB04[0] + (float)F(int, tb, 4 + ofs);
            w->SetPos(x, y);
        }
    }
    return 1;
}
