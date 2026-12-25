#include "port/types.h"
#include "game/widget.h"
struct TextWidget : public Widget { char more[0x50]; TextWidget() asm("fn_802D6D08"); };
struct SpriteWidget : public Widget { SpriteWidget() asm("fn_802D208C"); };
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
extern Globals* lbl_80404F64;
extern Dinky* lbl_80404EDC;
}

// Script: build the dinky-game HUD widgets (titles, labels, button sprites), all hidden.
extern "C" void fn_80021838(void) {
    lbl_80404EDC->st->w88 = new TextWidget;
    lbl_80404EDC->st->w88->SetFont(1, 0xff, 2, 2);
    lbl_80404EDC->st->w88->SetColor(0xff, 0xff, 0xff, 0xff);
    lbl_80404EDC->st->w88->SetBox(40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    lbl_80404EDC->st->w88->SetScale(0.5f, 0.5f);
    lbl_80404EDC->st->w88->SetPos(320.0f, 240.0f);
    lbl_80404EDC->st->w88->Hide();
    lbl_80404EDC->st->w98 = new TextWidget;
    lbl_80404EDC->st->w98->SetFont(1, 0xff, 2, 2);
    lbl_80404EDC->st->w98->SetColor(0xff, 0xff, 0xff, 0xff);
    lbl_80404EDC->st->w98->SetBox(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    lbl_80404EDC->st->w98->SetScale(0.5f, 0.5f);
    lbl_80404EDC->st->w98->SetPos(160.0f, 325.0f);
    lbl_80404EDC->st->w98->SetText("Player Picked");
    lbl_80404EDC->st->w98->Hide();
    lbl_80404EDC->st->w9c = new TextWidget;
    lbl_80404EDC->st->w9c->SetFont(1, 0xff, 2, 2);
    lbl_80404EDC->st->w9c->SetColor(0xff, 0xff, 0xff, 0xff);
    lbl_80404EDC->st->w9c->SetBox(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    lbl_80404EDC->st->w9c->SetScale(0.5f, 0.5f);
    lbl_80404EDC->st->w9c->SetPos(480.0f, 325.0f);
    lbl_80404EDC->st->w9c->SetText("Player Picked");
    lbl_80404EDC->st->w9c->Hide();
    lbl_80404EDC->st->wa0 = new TextWidget;
    lbl_80404EDC->st->wa0->SetFont(1, 0xff, 2, 2);
    lbl_80404EDC->st->wa0->SetColor(0xff, 0xff, 0xff, 0xff);
    lbl_80404EDC->st->wa0->SetBox(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    lbl_80404EDC->st->wa0->SetScale(0.5f, 0.5f);
    lbl_80404EDC->st->wa0->SetPos(480.0f, 200.0f);
    lbl_80404EDC->st->wa0->SetText("Free Play");
    lbl_80404EDC->st->wa0->Hide();
    lbl_80404EDC->st->wa4 = new TextWidget;
    lbl_80404EDC->st->wa4->SetFont(1, 0xff, 2, 2);
    lbl_80404EDC->st->wa4->SetColor(0xff, 0xff, 0xff, 0xff);
    lbl_80404EDC->st->wa4->SetBox(32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    lbl_80404EDC->st->wa4->SetScale(0.5f, 0.5f);
    lbl_80404EDC->st->wa4->SetPos(160.0f, 200.0f);
    lbl_80404EDC->st->wa4->SetText("Dinky Challenge");
    lbl_80404EDC->st->wa4->Hide();
    lbl_80404EDC->st->wa8 = new SpriteWidget;
    lbl_80404EDC->st->wa8->Init(lbl_80404F64->tex->icons, 0x16, 0, 1, 1);
    lbl_80404EDC->st->wa8->Reset();
    lbl_80404EDC->st->wa8->SetScale(0.0f, 0.0f);
    lbl_80404EDC->st->wa8->SetPos(410.0f, 37.0f);
    lbl_80404EDC->st->wa8->SetFlags(0x1000);
    lbl_80404EDC->st->wa8->Hide();
    lbl_80404EDC->st->wa8->Refresh();
    lbl_80404EDC->st->wb4 = new TextWidget;
    lbl_80404EDC->st->wb4->SetFont(1, 0xff, 2, 2);
    lbl_80404EDC->st->wb4->SetColor(0xff, 0xff, 0xff, 0xff);
    lbl_80404EDC->st->wb4->SetBox(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    lbl_80404EDC->st->wb4->SetScale(0.0f, 0.0f);
    lbl_80404EDC->st->wb4->SetPos(450.0f, 40.0f);
    lbl_80404EDC->st->wb4->SetText("Exit Dinky Temple");
    lbl_80404EDC->st->wb4->Hide();
    lbl_80404EDC->st->wac = new SpriteWidget;
    lbl_80404EDC->st->wac->Init(lbl_80404F64->tex->icons, 0x17, 0, 1, 1);
    lbl_80404EDC->st->wac->Reset();
    lbl_80404EDC->st->wac->SetScale(0.0f, 0.0f);
    lbl_80404EDC->st->wac->SetPos(410.0f, 72.0f);
    lbl_80404EDC->st->wac->SetFlags(0x1000);
    lbl_80404EDC->st->wac->Hide();
    lbl_80404EDC->st->wac->Refresh();
    lbl_80404EDC->st->wb8 = new TextWidget;
    lbl_80404EDC->st->wb8->SetFont(1, 0xff, 2, 2);
    lbl_80404EDC->st->wb8->SetColor(0xff, 0xff, 0xff, 0xff);
    lbl_80404EDC->st->wb8->SetBox(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    lbl_80404EDC->st->wb8->SetScale(0.0f, 0.0f);
    lbl_80404EDC->st->wb8->SetPos(450.0f, 75.0f);
    lbl_80404EDC->st->wb8->SetText("Next Option");
    lbl_80404EDC->st->wb8->Hide();
    lbl_80404EDC->st->wb0 = new SpriteWidget;
    lbl_80404EDC->st->wb0->Init(lbl_80404F64->tex->icons, 0x19, 0, 1, 1);
    lbl_80404EDC->st->wb0->Reset();
    lbl_80404EDC->st->wb0->SetScale(0.0f, 0.0f);
    lbl_80404EDC->st->wb0->SetPos(410.0f, 107.0f);
    lbl_80404EDC->st->wb0->SetFlags(0x1000);
    lbl_80404EDC->st->wb0->Hide();
    lbl_80404EDC->st->wb0->Refresh();
    lbl_80404EDC->st->wbc = new TextWidget;
    lbl_80404EDC->st->wbc->SetFont(1, 0xff, 2, 2);
    lbl_80404EDC->st->wbc->SetColor(0xff, 0xff, 0xff, 0xff);
    lbl_80404EDC->st->wbc->SetBox(24.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    lbl_80404EDC->st->wbc->SetScale(0.0f, 0.0f);
    lbl_80404EDC->st->wbc->SetPos(450.0f, 110.0f);
    lbl_80404EDC->st->wbc->SetText("Help");
    lbl_80404EDC->st->wbc->Hide();
}
