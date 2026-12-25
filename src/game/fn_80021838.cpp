#include "port/types.h"
#include "game/widget.h"
struct TextWidget : public Widget { char more[0x50]; TextWidget() asm("CTextItem_ctor"); };
struct SpriteWidget : public Widget { SpriteWidget() asm("CMenuItem_ctor"); };
struct DinkyHud {
    char pad[0x88];
    Widget *w88, *w8c, *w90, *w94, *w98, *w9c, *wa0, *wa4, *wa8, *wac, *wb0, *wb4, *wb8, *wbc;
};
struct Dinky {
    char pad[0xdc];
    DinkyHud* st;
};
struct Tex { char pad[0x19c]; void* icons; };
struct Globals { char pad[0x388c]; Tex* tex; };
extern "C" {
extern Globals* gWorld;
extern Dinky* gGame;
}

// Script: build the dinky-game HUD widgets (titles, labels, button sprites), all hidden.
extern "C" void DinkyTemple__InitializeText(void) {
    gGame->st->w88 = new TextWidget;
    gGame->st->w88->SetFont(1, 0xff, 2, 2);
    gGame->st->w88->SetColor(0xff, 0xff, 0xff, 0xff);
    gGame->st->w88->SetBox(40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->st->w88->SetScale(0.5f, 0.5f);
    gGame->st->w88->SetPos(320.0f, 240.0f);
    gGame->st->w88->Hide();
    gGame->st->w98 = new TextWidget;
    gGame->st->w98->SetFont(1, 0xff, 2, 2);
    gGame->st->w98->SetColor(0xff, 0xff, 0xff, 0xff);
    gGame->st->w98->SetBox(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->st->w98->SetScale(0.5f, 0.5f);
    gGame->st->w98->SetPos(160.0f, 325.0f);
    gGame->st->w98->SetText("Player Picked");
    gGame->st->w98->Hide();
    gGame->st->w9c = new TextWidget;
    gGame->st->w9c->SetFont(1, 0xff, 2, 2);
    gGame->st->w9c->SetColor(0xff, 0xff, 0xff, 0xff);
    gGame->st->w9c->SetBox(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->st->w9c->SetScale(0.5f, 0.5f);
    gGame->st->w9c->SetPos(480.0f, 325.0f);
    gGame->st->w9c->SetText("Player Picked");
    gGame->st->w9c->Hide();
    gGame->st->wa0 = new TextWidget;
    gGame->st->wa0->SetFont(1, 0xff, 2, 2);
    gGame->st->wa0->SetColor(0xff, 0xff, 0xff, 0xff);
    gGame->st->wa0->SetBox(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->st->wa0->SetScale(0.5f, 0.5f);
    gGame->st->wa0->SetPos(480.0f, 200.0f);
    gGame->st->wa0->SetText("Free Play");
    gGame->st->wa0->Hide();
    gGame->st->wa4 = new TextWidget;
    gGame->st->wa4->SetFont(1, 0xff, 2, 2);
    gGame->st->wa4->SetColor(0xff, 0xff, 0xff, 0xff);
    gGame->st->wa4->SetBox(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    gGame->st->wa4->SetScale(0.5f, 0.5f);
    gGame->st->wa4->SetPos(160.0f, 200.0f);
    gGame->st->wa4->SetText("Dinky Challenge");
    gGame->st->wa4->Hide();
    gGame->st->wa8 = new SpriteWidget;
    gGame->st->wa8->Init(gWorld->tex->icons, 0x16, 0, 1, 1);
    gGame->st->wa8->Reset();
    gGame->st->wa8->SetScale(0.0f, 0.0f);
    gGame->st->wa8->SetPos(410.0f, 37.0f);
    gGame->st->wa8->SetFlags(0x1000);
    gGame->st->wa8->Hide();
    gGame->st->wa8->Refresh();
    gGame->st->wb4 = new TextWidget;
    gGame->st->wb4->SetFont(1, 0xff, 2, 2);
    gGame->st->wb4->SetColor(0xff, 0xff, 0xff, 0xff);
    gGame->st->wb4->SetBox(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    gGame->st->wb4->SetScale(0.0f, 0.0f);
    gGame->st->wb4->SetPos(450.0f, 40.0f);
    gGame->st->wb4->SetText("Exit Dinky Temple");
    gGame->st->wb4->Hide();
    gGame->st->wac = new SpriteWidget;
    gGame->st->wac->Init(gWorld->tex->icons, 0x17, 0, 1, 1);
    gGame->st->wac->Reset();
    gGame->st->wac->SetScale(0.0f, 0.0f);
    gGame->st->wac->SetPos(410.0f, 72.0f);
    gGame->st->wac->SetFlags(0x1000);
    gGame->st->wac->Hide();
    gGame->st->wac->Refresh();
    gGame->st->wb8 = new TextWidget;
    gGame->st->wb8->SetFont(1, 0xff, 2, 2);
    gGame->st->wb8->SetColor(0xff, 0xff, 0xff, 0xff);
    gGame->st->wb8->SetBox(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    gGame->st->wb8->SetScale(0.0f, 0.0f);
    gGame->st->wb8->SetPos(450.0f, 75.0f);
    gGame->st->wb8->SetText("Next Option");
    gGame->st->wb8->Hide();
    gGame->st->wb0 = new SpriteWidget;
    gGame->st->wb0->Init(gWorld->tex->icons, 0x19, 0, 1, 1);
    gGame->st->wb0->Reset();
    gGame->st->wb0->SetScale(0.0f, 0.0f);
    gGame->st->wb0->SetPos(410.0f, 107.0f);
    gGame->st->wb0->SetFlags(0x1000);
    gGame->st->wb0->Hide();
    gGame->st->wb0->Refresh();
    gGame->st->wbc = new TextWidget;
    gGame->st->wbc->SetFont(1, 0xff, 2, 2);
    gGame->st->wbc->SetColor(0xff, 0xff, 0xff, 0xff);
    gGame->st->wbc->SetBox(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    gGame->st->wbc->SetScale(0.0f, 0.0f);
    gGame->st->wbc->SetPos(450.0f, 110.0f);
    gGame->st->wbc->SetText("Help");
    gGame->st->wbc->Hide();
}
