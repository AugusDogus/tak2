// The title screen: the logo, "Press START", and the way from there to the main menu.
#define OWNS_8005F440
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

extern "C" {
// If one of them is set, the game does not wait for START.
extern S32 lbl_80404EE4;
extern S32 lbl_80404EE8;
}

void TitleScreen::Setup() {
    MenuPage::Setup();
    AddChild(&logo);
    AddChild(&pressStart);
    if (gWorld->setup->state == SETUP_TITLE) ShowTitle();
    fadeTime = -1.0f;
}

void TitleScreen::ShowTitle() {
    if (!lbl_80404EE4 && !lbl_80404EE8) gInput->ResetPlayers();
    LoadTextures("shell\\titlescr.dbl");
    logo.Init(GetTextures(), 0, 0, 1, 1);
    logo.UseImageSize();
    logo.SetScale(1.2f, 1.2f);
    logo.SetPivot(0.5f, 0.5f);
    logo.SetScreenPos(0.5f, 0.4f);
    logo.SetLayer(0x7000);
    pressStart.SetText("Press START");
    pressStart.SetSpacing(-4.0f);
    pressStart.SetScreenPos(0.5f, 0.85f);
    pressStart.SetPivot(0.5f, 0.5f);
    pressStart.SetLineHeight(32.0f);
    pressStart.SetLayer(0x4000);
    pressStart.SetShadow(1, 0xFF, 2, 2);
    pressStart.ShowSelf();
    gWorld->setup->state = SETUP_TITLE;
}

// Fades the logo out in 0.2 seconds; Update opens the main menu after that.
void TitleScreen::FadeOut() {
    fadeTime = 0.2f;
    logo.EnsureAnimSet(0);
    logo.anims->treeColor.a.SetKey(0.0f, logo.props.treeColor.a);
    logo.anims->treeColor.a.SetKey(fadeTime - 0.001f, logo.props.treeColor.a);
    logo.anims->treeColor.a.SetKey(fadeTime, 0.0f);
    logo.anims->treeColor.a.Restart(0);
    pressStart.HideSelf();
    Gfx__SetClearColorEnabled(1);
}

// Called when the state of the title screen has changed: starts the fade after START, else opens the main menu.
void TitleScreen::TitleScreen_v126() {
    if (gWorld->setup->state == SETUP_TITLE_CLOSING) {
        FadeOut();
        gGame->menuScreen = 0;
        gGame->templeEnterWay = 0;
        gGame->unk_00C8 = 0;
        gGame->dinkyLevel = LEVEL_D_PHNX;
    } else {
        CWorld__SetupMainMenu(gWorld);
        gWorld->setup->state = SETUP_MAIN_MENU;
        gGame->moviePlaying = 0;
        gGame->idleTime = 0.0f;
    }
}

void TitleScreen::TitleScreen_v127() { Gfx__SetClearColorEnabled(1); }

void TitleScreen::Update() {
    MenuPage::Update();
    // Two tests: the compiler would turn state != 1 && state != 2 into one.
    int state = gWorld->setup->state;
    if (state != SETUP_TITLE) {
        if (state != SETUP_TITLE_CLOSING) return;
    }
    if (fadeTime > 0.0f) {
        fadeTime -= gTime.dt;
        if (fadeTime <= 0.0f) {
            fadeTime = -1.0f;
            gWorld->setup->state = SETUP_MAIN_MENU;
            gGame->moviePlaying = 0;
            gGame->idleTime = 0.0f;
            TitleScreen_v126();
        }
    }
}

// TitleScreen::Clear
extern "C" void TitleScreen__Clear(TitleScreen* self) { self->logo.Clear(); }

void TitleScreen::MenuPage_v116() {}
void TitleScreen::MenuPage_v117() {}
void TitleScreen::MenuPage_v120() {}
void TitleScreen::MenuPage_v121() {}
