// The title screen: the logo, "Press START", and the way from there to the main menu.
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

void TitleScreen::Setup() {
    MenuPage::Setup();
    AddChild(&logo);
    AddChild(&pressStart);
    if (gWorld->setup->state == SETUP_TITLE) ShowTitle();
    hideTime = -1.0f;
}

void TitleScreen::ShowTitle() {
    if (!gSkipTitleOnce && !gSkipTitle) gInput->ResetPlayers();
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

// Takes "Press START" away at once and the logo after 0.2 seconds; then Update opens the main menu.
void TitleScreen::HideTitle() {
    hideTime = 0.2f;
    logo.EnsureAnimSet(0);
    logo.anims->treeColor.a.SetKey(0.0f, logo.props.treeColor.a);
    logo.anims->treeColor.a.SetKey(hideTime - 0.001f, logo.props.treeColor.a);
    logo.anims->treeColor.a.SetKey(hideTime, 0.0f);
    logo.anims->treeColor.a.Restart(0);
    pressStart.HideSelf();
    Gfx__SetClearColorEnabled(1);
}

// Called when the state of the title screen has changed: takes the title away after START, else opens the main menu.
void TitleScreen::OnStateChanged() {
    if (gWorld->setup->state == SETUP_TITLE_CLOSING) {
        HideTitle();
        gGame->menuScreen = 0;
        gGame->templeEnterWay = 0;
        gGame->choosingPlayers = 0;
        gGame->dinkyLevel = LEVEL_D_PHNX;
    } else {
        CWorld__SetupMainMenu(gWorld);
        gWorld->setup->state = SETUP_MAIN_MENU;
        gGame->moviePlaying = 0;
        gGame->idleTime = 0.0f;
    }
}

void TitleScreen::EnableClearColor() { Gfx__SetClearColorEnabled(1); }

void TitleScreen::Update() {
    MenuPage::Update();
    // Two tests: the compiler would turn state != 1 && state != 2 into one.
    int state = gWorld->setup->state;
    if (state != SETUP_TITLE) {
        if (state != SETUP_TITLE_CLOSING) return;
    }
    if (hideTime > 0.0f) {
        hideTime -= gTime.dt;
        if (hideTime <= 0.0f) {
            hideTime = -1.0f;
            gWorld->setup->state = SETUP_MAIN_MENU;
            gGame->moviePlaying = 0;
            gGame->idleTime = 0.0f;
            OnStateChanged();
        }
    }
}

void TitleScreen::Clear() { logo.Clear(); }

void TitleScreen::OnUp() {}
void TitleScreen::OnDown() {}
void TitleScreen::OnSelect() {}
void TitleScreen::OnCancel() {}
