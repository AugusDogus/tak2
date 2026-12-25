// The screen of a level (PauseMenu): building it when the level starts, and drawing it.
#define OWNS_80058818
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

void PauseMenu::Setup() {
    PauseMenu_v108();
    LoadTextures();
    levelEnded = 0;
    BuildPauseMenu();
    AddChild(&warpDialog);
    AddChild(&messageBox);
    AddChild(&hintBox);
    AddChild(&unk_802E4);
    AddChild(&alchemy);
    OpenTitleScreen();

    // Fades in from black.
    tint.Init(textures, kNoImage, 0, 1, 1);
    tint.SetLayer(0xF7FF);
    tint.SetColor(0.0f, 0.0f, 0.0f, 1.0f);
    FadeTint(0.3f, 0.0f, 0.0f, 0.0f, 0.0f);

    shopList.Init(textures, 9, 0, 1, 1);
    shopList.SetPivot(0.5f, 0.5f);
    float x = GetScreenWidthF() * 0.5f;
    shopList.SetPos(x, GetScreenHeightF() * 0.5f);
    shopList.SetSize(320.0f, 256.0f);
    shopList.SetTitleStyle(64.0f, -4.0f, 0.5f);
    shopList.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    shopList.SetTitleShadow(1, 255, 2, 2);
    shopList.SetMessageStyle(40.0f, -4.0f, 0.5f);
    shopList.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    shopList.SetMessageShadow(1, 255, 2, 2);
    shopList.SetMargins(0.0f, 0.0f, 0.0f, 48.0f);
    shopList.frame.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    shopList.backFrame.CopyColor(&shopList.frame.title);
    shopList.Transition(0.0f, 0);
    shopList.hints.SetLabelStyles(32.0f, -4.0f, 0.5f);
    shopList.hints.SetHint(0, "Continue", textures, 0x17);
    AddChild(&shopList);

    recordTime = gTime.prevTime;
    AddChild(&recordBanner);
    AddChild(&healthFrame);
    healthFrame.SetAlpha(0.0f);
    AddChild(&healthFill);
    AddChild(&healthIcon);
    AddChild(&unk_6CF38);
    AddChild(&unk_6D124);
    AddChild(&unk_6D310);
    AddChild(&unk_6D4FC);
    resultsDone = 0;
    resultsClosed = 0;
    shopList.Open(0.0f, 0);
    shopList.Transition(0.0f, 0);
    unk_6CA34.EnsureAnimSet(0);
    unk_6CBD0.EnsureAnimSet(0);
    recordShown = 0;
    fn_8003CD24(0);
    resultsDone = 0;
    levelEnded = 0;
    unk_6CF20 = 0;
    warpHeld = 0;
    messageOpen = 0;
    unk_6CF34 = 0;
    unk_6CF30 = 0;
}

void PauseMenu::Draw() {
    GameSetup* setup = gWorld->setup;
    if (setup->state == SETUP_LEVEL && setup->level == LEVEL_INTRO) ((MenuPage*)MenuPage__GetFirst())->Clear();
    MenuItem::Draw();
}
