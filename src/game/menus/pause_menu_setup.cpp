// The screen of a level (PauseMenu): building it when the level starts, and drawing it.
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

void PauseMenu::Setup() {
    OnSetup();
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

    helpIconTime = gTime.prevTime;
    AddChild(&helpIcon);
    AddChild(&healthFrame);
    healthFrame.SetAlpha(0.0f);
    AddChild(&healthFill);
    AddChild(&healthIcon);
    AddChild(&levelTitle);
    AddChild(&objectiveText);
    AddChild(&bonusText);
    AddChild(&unk_6D4FC);
    statusShown = 0;
    statusExpired = 0;
    shopList.Open(0.0f, 0);
    shopList.Transition(0.0f, 0);
    unk_6CA34.EnsureAnimSet(0);
    unk_6CBD0.EnsureAnimSet(0);
    helpIconShown = 0;
    Menus__SetUnusedFlag(0);
    statusShown = 0;
    levelEnded = 0;
    notSetUp = 0;
    warpHeld = 0;
    messageOpen = 0;
    ignoreSelect = 0;
    templeMessageOpen = 0;
}

void PauseMenu::Draw() {
    GameSetup* setup = gWorld->setup;
    if (setup->state == SETUP_LEVEL && setup->level == LEVEL_INTRO) MenuPage__GetFirst()->Clear();
    MenuItem::Draw();
}

// The cheat of the pause menu (RecordCheat), defined in front of the variables of the debug overlay as in the original

// Bits of the buttons in a cheat.
enum {
    kPauseCheatUp = 0x1,
    kPauseCheatDown = 0x2,
    kPauseCheatLeft = 0x4,
    kPauseCheatRight = 0x8,
    kPauseCheatY = 0x10,
    kPauseCheatA = 0x20,
    kPauseCheatB = 0x40,
    kPauseCheatX = 0x80,
    kPauseCheatSelect = 0x100,
    kPauseCheatStart = 0x200
};

extern "C" {
S32 kCheatButtons[8] = { kPauseCheatB, kPauseCheatX, kPauseCheatY, kPauseCheatY, kPauseCheatB, kPauseCheatX, kPauseCheatY, kPauseCheatY };
S32 gCheatInput[8] = { 0 };             // the last buttons pressed in the pause menu, a ring
static S32 sUnusedCheatButtons[8] = { kPauseCheatB, kPauseCheatX, kPauseCheatB, kPauseCheatX, kPauseCheatB, kPauseCheatX, kPauseCheatB, kPauseCheatX };
S32 gCheatInputCount = 0;               // number of entries written to gCheatInput
}
