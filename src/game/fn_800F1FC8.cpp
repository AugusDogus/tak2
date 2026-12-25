// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=4
#include "port/types.h"
#include "game/vtab.h"
// HUD widget (vtable at +0x198); text widgets are 0x1ec bytes, sprites 0x19c.
struct Widget {
    char data[0x198];
    virtual ~Widget();
    virtual void Init(void* tex, int id, int, int, int);   // +0x10
    VS4(a)
    virtual void Refresh();                                // +0x38
    VS8(b) VS4(c)
    virtual void SetPos(float x, float y);                 // +0xa0
    VS3(d)
    virtual void SetSize(float, float);                    // +0xc0
    VS3(e)
    virtual void SetScale(float x, float y);               // +0xe0
    VS4(f)
    virtual void SetColor(int r, int g, int b, int a);     // +0x108
    VS8(g) VS8(h)
    virtual void SetFlags(int);                            // +0x190
    VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS4(o)
    virtual void SetText(const char*);                     // +0x338
    VS8(p) VS8(q) VS5(r)
    virtual void SetFade(float);                           // +0x3e8
};
struct SpriteWidget : Widget { SpriteWidget() asm("fn_802D208C"); };
struct TextWidget : Widget { char more[0x50]; TextWidget() asm("fn_802D6D08"); };
struct Entry { S32 used; GP(char) text; GP(Widget) w; };
struct Hud {
    Entry e[13];             // the item list
    GP(char) hint;           // +0x9c
    GP(char) hint2;          // +0xa0
    GP(char) lineA;          // +0xa4
    GP(char) lineB;          // +0xa8
    GP(Widget) iconA;        // +0xac
    GP(Widget) iconB;        // +0xb0
    GP(Widget) hintText;     // +0xb4
    GP(Widget) listBack;     // +0xb8
    GP(Widget) back;         // +0xbc
    GP(Widget) textA;        // +0xc0
    GP(Widget) textB;        // +0xc4
};
struct ItemPlace { S32 x, y; F32 ax, ay; };
struct Level { char pad0[0x10]; S32 mode; };
struct Game { char pad0[0x3a0]; GP(Level) level; };
extern "C" {
extern Hud lbl_803A15E8[];               // HUD slot records
extern GP(Hud) lbl_804050EC;             // current HUD slot
extern GP(void) lbl_80406428;            // sprite texture
extern GP(void) lbl_80406424;            // sprite texture for the list background
extern ItemPlace lbl_803A1518[];         // list item placement table
extern GP(Game) lbl_80404F64;
float fn_802D2388();                     // screen width
float fn_802D23D4();                     // screen height
int fn_800F1EFC();
int fn_80190D44(const char*, const char*);   // strcmp
}

// Build the HUD widgets of slot idx: either the title/hint set (background sprite plus up to four text lines) or, when the
// record already has its background, the list set (background sprite and one text widget per used entry of the 13 items).
// Returns 1 when something was built.
extern "C" int fn_800F1FC8(int idx)
{
    lbl_804050EC = &lbl_803A15E8[idx];
    if (!lbl_804050EC->back) {
        lbl_804050EC->back = new SpriteWidget;
        lbl_804050EC->back->Init(lbl_80406428, 0, 0, 1, 1);
        lbl_804050EC->back->SetScale(0.5f, 0.5f);
        lbl_804050EC->back->SetPos(fn_802D2388() * 0.5f, fn_802D23D4() * 0.5f);
        lbl_804050EC->back->SetFlags(0x1500);
        lbl_804050EC->back->SetSize(40.0f, 30.0f);
        lbl_804050EC->back->Refresh();
        if (lbl_804050EC->lineA) {
            lbl_804050EC->iconA = new SpriteWidget;
            lbl_804050EC->iconA->Init(lbl_80406428, 1, 0, 1, 1);
            lbl_804050EC->iconA->SetScale(0.5f, 0.5f);
            lbl_804050EC->iconA->SetPos(100.0f, 360.0f);
            lbl_804050EC->iconA->SetFlags(0x3000);
            lbl_804050EC->iconA->SetSize(1.0f, 1.0f);
            lbl_804050EC->iconA->Refresh();
            lbl_804050EC->textA = new TextWidget;
            lbl_804050EC->textA->SetColor(0xd9, 0xaa, 0x6d, 0xff);
            lbl_804050EC->textA->SetSize(0.9f, 0.9f);
            lbl_804050EC->textA->SetScale(0.0f, 0.5f);
            lbl_804050EC->textA->SetPos(125.0f, 360.0f);
            lbl_804050EC->textA->SetFlags(0x3000);
            lbl_804050EC->textA->SetFade(0.0f);
            lbl_804050EC->textA->SetText(lbl_804050EC->lineA);
            lbl_804050EC->textA->Refresh();
        }
        if (lbl_804050EC->lineB) {
            lbl_804050EC->iconB = new SpriteWidget;
            lbl_804050EC->iconB->Init(lbl_80406428, 2, 0, 1, 1);
            lbl_804050EC->iconB->SetScale(0.5f, 0.5f);
            lbl_804050EC->iconB->SetPos(100.0f, 400.0f);
            lbl_804050EC->iconB->SetFlags(0x3000);
            lbl_804050EC->iconB->SetSize(1.0f, 1.0f);
            lbl_804050EC->iconB->Refresh();
            lbl_804050EC->textB = new TextWidget;
            lbl_804050EC->textB->SetColor(0xd9, 0xaa, 0x6d, 0xff);
            lbl_804050EC->textB->SetSize(0.9f, 0.9f);
            lbl_804050EC->textB->SetScale(0.0f, 0.5f);
            lbl_804050EC->textB->SetPos(125.0f, 400.0f);
            lbl_804050EC->textB->SetFlags(0x3000);
            lbl_804050EC->textB->SetFade(0.0f);
            lbl_804050EC->textB->SetText(lbl_804050EC->lineB);
            lbl_804050EC->textB->Refresh();
        }
        if (lbl_804050EC->hint && lbl_80404F64->level->mode == 1) {
            lbl_804050EC->hintText = new TextWidget;
            lbl_804050EC->hintText->SetColor(0xd9, 0xaa, 0x6d, 0xff);
            lbl_804050EC->hintText->SetSize(1.0f, 1.0f);
            lbl_804050EC->hintText->SetScale(0.5f, 0.5f);
            lbl_804050EC->hintText->SetPos(fn_802D2388() * 0.5f, fn_802D23D4() * 0.41666666f);
            lbl_804050EC->hintText->SetFlags(0x3000);
            lbl_804050EC->hintText->SetFade(0.5f);
            lbl_804050EC->hintText->SetText(lbl_804050EC->hint);
            lbl_804050EC->hintText->Refresh();
            return 1;
        }
        if (lbl_804050EC->hint2) {
            lbl_804050EC->hintText = new TextWidget;
            lbl_804050EC->hintText->SetColor(0xd9, 0xaa, 0x6d, 0xff);
            lbl_804050EC->hintText->SetSize(1.0f, 1.0f);
            lbl_804050EC->hintText->SetScale(0.5f, 0.5f);
            lbl_804050EC->hintText->SetPos(fn_802D2388() * 0.5f, fn_802D23D4() * 0.41666666f);
            lbl_804050EC->hintText->SetFlags(0x3000);
            lbl_804050EC->hintText->SetFade(0.5f);
            lbl_804050EC->hintText->SetText(lbl_804050EC->hint2);
            lbl_804050EC->hintText->Refresh();
            return 1;
        }
    }
    if (lbl_804050EC->hintText) {
        delete lbl_804050EC->hintText;
        lbl_804050EC->hintText = 0;
    }
    if (lbl_804050EC->iconA) {
        delete lbl_804050EC->iconA;
        lbl_804050EC->iconA = 0;
        if (lbl_804050EC->textA) delete lbl_804050EC->textA;
    }
    if (lbl_804050EC->iconB) {
        delete lbl_804050EC->iconB;
        lbl_804050EC->iconB = 0;
        if (lbl_804050EC->textB) delete lbl_804050EC->textB;
    }
    if (lbl_804050EC->listBack) return 0;
    lbl_804050EC->listBack = new SpriteWidget;
    lbl_804050EC->listBack->Init(lbl_80406424, fn_800F1EFC(), 0, 1, 1);
    lbl_804050EC->listBack->SetScale(0.5f, 0.5f);
    lbl_804050EC->listBack->SetPos(fn_802D2388() * 0.5f, fn_802D23D4() * 0.5f);
    lbl_804050EC->listBack->SetFlags(0x2000);
    lbl_804050EC->listBack->SetSize(1.6f, 1.6f);
    lbl_804050EC->listBack->Refresh();
    for (int i = 0; i < 13; i++) {
        if (lbl_804050EC->e[i].used) {
            lbl_804050EC->e[i].w = new TextWidget;
            lbl_804050EC->e[i].w->SetColor(0xd9, 0xaa, 0x6d, 0xff);
            lbl_804050EC->e[i].w->SetSize(0.75f, 0.75f);
            lbl_804050EC->e[i].w->SetScale(lbl_803A1518[i].ax, lbl_803A1518[i].ay);
            lbl_804050EC->e[i].w->SetPos(fn_802D2388() * 0.5f + lbl_803A1518[i].x, fn_802D23D4() * 0.5f + lbl_803A1518[i].y);
            lbl_804050EC->e[i].w->SetFlags(0x3000);
            lbl_804050EC->e[i].w->SetFade(1.0f);
            lbl_804050EC->e[i].w->SetText(lbl_804050EC->e[i].text);
            lbl_804050EC->e[i].w->Refresh();
            if (lbl_804050EC->e[i].text && fn_80190D44(lbl_804050EC->e[i].text, "Juju hover") == 0) {
                lbl_804050EC->e[i].w->SetScale(0.0f, lbl_803A1518[i].ay);
                lbl_804050EC->e[i].w->SetPos(fn_802D2388() * 0.5f + (lbl_803A1518[i].x + 5.0f), fn_802D23D4() * 0.5f + lbl_803A1518[i].y);
            }
        }
    }
    return 1;
}
