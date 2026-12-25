// The "Control Information" screen of the pause menu: what the buttons do in the current level.
#define OWNS_8004C9D4
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

// Images in shell\gadgets.dbl. The buttons were worked out from their use.
enum GadgetImage {
    kGadgetPanel = 9,
    kGadgetY = 0x16,
    kGadgetA = 0x17,
    kGadgetB = 0x18,
    kGadgetX = 0x19,
    kGadgetL = 0x1A,
    kGadgetR = 0x1B,
    kGadgetZ = 0x1C,
    kGadgetStick = 0x1D
};

// Ids of the list entries, each gets the picture of one control.
enum ControlId {
    kControlY = 0x117,
    kControlB = 0x118,
    kControlA = 0x119,
    kControlX = 0x11A,
    kControlR2 = 0x11B,             // R again, no entry has it
    kControlL = 0x11C,
    kControlR = 0x11D,
    kControlL2 = 0x11E,             // L again, with a taller picture
    kControlStick = 0x120,
    kControlZ = 0x121
};

// Fills the list with the actions of the current level: one column, or two in a wider window.
void ControlInfoMenu::Setup() {
    float w, h;
    LoadTextures("shell\\gadgets.dbl");
    Init(GetTextures(), kGadgetPanel, 0, 1, 1);
    const char* text = "Control Information";
    SetScreenPos(0.5f, 0.5f);
    SetTitle(text);
    SetTitleStyle(48.0f, -4.0f, 0.5f);
    SetTitleShadow(1, 0xFF, 2, 2);
    SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    SetMargins(0.0f, 0.0f, 0.0f, 40.0f);
    backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    list.Reset();
    list.SetEntryStyle(28.0f, -4.0f, 0.0f);
    list.SetEntryShadow(1, 0xFF, 2, 2);
    list.SetEntryPivot(0.5f);
    list.SetEntryColor(0.87f, 0.66f, 0.24f, 1.0f);
    list.SetSelectedColor(0.87f, 0.66f, 0.24f, 1.0f);
    list.SetSelectedScale(1.0f, 1.0f);
    list.SetOffset(0.0f, 0.0f);

    CAvatar* player = gWorld->GetPlayer(0);
    switch (gWorld->setup->level) {
    case LEVEL_D_GLIDE:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.AddItem("Turn/Pitch in Air", kControlStick);
        list.AddItem("Jump/Glide", kControlA);
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.38f + frame.title.lineHeight);
        break;
    case LEVEL_D_SKEE:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.AddItem("Turn/Aim", kControlStick);
        list.AddItem("Shoot", kControlB);
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.38f + frame.title.lineHeight);
        break;
    case LEVEL_D_FLEA:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.AddItem("Turn/Aim", kControlStick);
        list.AddItem("Launch Flea", kControlA);
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.36f + frame.title.lineHeight);
        break;
    case LEVEL_ST1N4:
    case LEVEL_D_PULT:
        list.AddItem("Launch Stone", kControlB);
        list.AddItem("Brake/Back up", kControlX);
        list.AddItem("Gas", kControlA);
        list.AddItem("Turn/Pitch in Air", kControlStick);
        list.AddItem("Mana Boost", kControlL);
        list.SetColumnCount(2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        break;
    case LEVEL_D_VINE:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.AddItem("Jump", kControlA);
        list.AddItem("Turn", kControlStick);
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.38f + frame.title.lineHeight);
        break;
    case LEVEL_D_DART:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.AddItem("Jump", kControlA);
        list.AddItem("Turn/Move", kControlStick);
        list.AddItem("Mana Boost", kControlL);
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.38f + frame.title.lineHeight);
        break;
    case LEVEL_D_ARENA:
        list.AddItem("Jump", kControlA);
        list.AddItem("Turn/Move", kControlStick);
        list.AddItem("Attack", kControlB);
        list.AddItem("Grenade", kControlY);
        list.AddItem("Mana Boost", kControlL);
        list.SetColumnCount(2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        break;
    case LEVEL_D_TENNIS:
        list.AddItem("Jump", kControlA);
        list.AddItem("Turn/Move", kControlStick);
        list.AddItem("Attack", kControlB);
        list.AddItem("Throw/Ranged", kControlY);
        list.AddItem("Mana Boost", kControlL);
        list.SetColumnCount(2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        break;
    case LEVEL_D_FROGGER:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.AddItem("Jump", kControlA);
        list.AddItem("Turn/Move", kControlStick);
        list.AddItem("Tongue Grab", kControlB);
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.38f + frame.title.lineHeight);
        break;
    case LEVEL_ST1RR2:
        list.AddItem("Attack", kControlB);
        // fall through
    case LEVEL_ST1RR1:
    case LEVEL_D_KUALIFIER:
    case LEVEL_D_KRASHKOURSE:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.AddItem("Jump", kControlA);
        list.AddItem("Duck", kControlX);
        list.AddItem("Turn/Speed Control", kControlStick);
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.38f + frame.title.lineHeight);
        break;
    case LEVEL_ST2RR3:
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.AddItem("Jump", kControlA);
        list.AddItem("Duck", kControlX);
        list.AddItem("Turn/Speed Control", kControlStick);
        list.AddItem("Juju hover", kControlL);
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.36f + frame.title.lineHeight);
        break;
    case LEVEL_D_PHNX:
        list.AddItem("Jump", kControlA);
        list.AddItem("Brake", kControlY);
        list.AddItem("Turn Left/Right", kControlStick);
        list.AddItem("Attack", kControlB);
        list.SetColumnCount(1);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.SetPos(w * 0.52f, list.GetHeight() * 0.36f + frame.title.lineHeight);
        break;
    case LEVEL_D_MUMMY:
    case LEVEL_D_FRENZY:
        list.AddItem("Turn/Move", kControlStick);
        list.AddItem("Attack", kControlB);
        list.AddItem("Jump", kControlA);
        list.AddItem("Throw/Ranged", kControlY);
        list.AddItem("Mana Boost", kControlL);
        list.SetColumnCount(2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        break;
    case LEVEL_D_HEAD:
        list.AddItem("Turn/Move", kControlStick);
        list.AddItem("Attack", kControlB);
        list.AddItem("Jump", kControlA);
        list.AddItem("Mana Boost", kControlL);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.36f + frame.title.lineHeight);
        break;
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK:
        list.AddItem("Jump", kControlA);
        list.AddItem("Grind", kControlY);
        list.AddItem("Turn/Brake", kControlStick);
        list.AddItem("Grab", kControlB);
        list.AddItem("Drift Left In Air", kControlL2);
        list.AddItem("Drift Right In Air", kControlR);
        list.AddItem("Turbo", kControlZ);
        list.SetColumnCount(2);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        break;
    case LEVEL_ST1N1:
        list.AddItem("Throw/Ranged", kControlY);
        list.AddItem("Use Weapon", kControlB);
        list.AddItem("Jump", kControlA);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.SetColumnCount(1);
        list.SetPos(w * 0.52f, list.GetHeight() * 0.36f + frame.title.lineHeight);
        break;
    case LEVEL_ST1D1:
    case LEVEL_ST1D2:
        list.AddItem("Throw/Ranged", kControlY);
        list.AddItem("Use Weapon", kControlB);
        list.AddItem("Jump", kControlA);
        list.AddItem("Use", kControlX);
        list.AddItem("Juju", kControlL);
        list.AddItem("Ready Jibolba", kControlZ);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        list.SetColumnCount(2);
        list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        break;
    case LEVEL_ST1N2:
        list.AddItem("Throw/Ranged", kControlY);
        list.AddItem("Use Weapon", kControlB);
        list.AddItem("Jump", kControlA);
        list.AddItem("Juju", kControlL);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.SetColumnCount(1);
        list.SetPos(w * 0.5f, list.GetHeight() * 0.36f + frame.title.lineHeight);
        break;
    case LEVEL_ST1N3:
        list.AddItem("Throw/Ranged", kControlY);
        list.AddItem("Use Weapon", kControlB);
        list.AddItem("Jump", kControlA);
        list.AddItem("Juju", kControlL);
        list.AddItem("Weapon Select", kControlR);
        w = GetScreenWidthF() * 0.5f;
        h = GetScreenHeightF() * 0.63f;
        list.SetColumnCount(1);
        list.SetPos(w * 0.5f, list.GetHeight() * 0.36f + frame.title.lineHeight);
        break;
    case LEVEL_FINAL:
        if (player->guises.current != GUISE_GUARDIAN) {
            list.AddItem("Throw/Ranged", kControlY);
            list.AddItem("Use Weapon", kControlB);
            list.AddItem("Jump", kControlA);
            list.AddItem("Use", kControlX);
            list.AddItem("Juju", kControlL);
            list.AddItem("Weapon Select", kControlR);
            w = GetScreenWidthF() * 0.7f;
            h = GetScreenHeightF() * 0.63f;
            list.SetColumnCount(2);
            list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        } else {
            list.AddItem("Throw", kControlY);
            list.AddItem("Catch/Blue Magic", kControlB);
            list.AddItem("Catch/Blue Magic", kControlX);
            list.AddItem("Move Left/Right", kControlStick);
            w = GetScreenWidthF() * 0.5f;
            h = GetScreenHeightF() * 0.63f;
            list.SetColumnCount(1);
            list.SetPos(w * 0.52f, list.GetHeight() * 0.38f + frame.title.lineHeight);
        }
        break;
    case LEVEL_ARENA:
    case LEVEL_DRMTWR:
    case LEVEL_ST2MJINT:
    case LEVEL_ST2RWA:
    case LEVEL_ST2RWB:
    case LEVEL_ST2RWC:
    case LEVEL_DRMFORT:
        list.AddItem("Throw/Ranged", kControlY);
        list.AddItem("Use Weapon", kControlB);
        list.AddItem("Jump", kControlA);
        list.AddItem("Use", kControlX);
        list.AddItem("Juju", kControlL);
        list.AddItem("Weapon Select", kControlR);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        list.SetColumnCount(2);
        list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        break;
    default:
        list.AddItem("Throw/Ranged", kControlY);
        list.AddItem("Use Weapon", kControlB);
        list.AddItem("Jump", kControlA);
        list.AddItem("Use", kControlX);
        list.AddItem("Juju", kControlL);
        list.AddItem("Weapon Select", kControlR);
        list.AddItem("Ready Jibolba", kControlZ);
        w = GetScreenWidthF() * 0.7f;
        h = GetScreenHeightF() * 0.63f;
        list.SetColumnCount(2);
        list.SetPos(w * 0.5f, list.GetHeight() * 0.6f + frame.title.lineHeight);
        break;
    }

    SetSize(w, h);
    list.SetItemIcons(kControlY, GetTextures(), kGadgetY, -1);
    list.SetItemIcons(kControlB, GetTextures(), kGadgetB, -1);
    list.SetItemIcons(kControlA, GetTextures(), kGadgetA, -1);
    list.SetItemIcons(kControlX, GetTextures(), kGadgetX, -1);
    list.SetItemIcons(kControlR2, GetTextures(), kGadgetR, -1);
    list.SetItemIcons(kControlL, GetTextures(), kGadgetL, -1);
    list.SetItemIcons(kControlR, GetTextures(), kGadgetR, -1);
    list.SetItemIcons(kControlL2, GetTextures(), kGadgetL, -1);
    list.SetItemIcons(kControlStick, GetTextures(), kGadgetStick, -1);
    list.SetItemIcons(kControlZ, GetTextures(), kGadgetZ, -1);
    list.SetItemIconScale(kControlZ, 1.4f, 0.8f);
    list.SetItemIconOffset(kControlZ, -10.0f, 0.0f);
    list.SetItemIconScale(kControlL, 1.4f, 0.8f);
    list.SetItemIconOffset(kControlL, -10.0f, 0.0f);
    list.SetItemIconScale(kControlR, 1.4f, 1.1f);
    list.SetItemIconScale(kControlL2, 1.4f, 1.1f);
    list.SetItemIconOffset(kControlR, -10.0f, 0.0f);
    list.SetItemIconOffset(kControlL2, -10.0f, 0.0f);
    list.SetEntryGap(10.0f);
    list.SetMargins(4.0f, 4.0f, 4.0f, 4.0f);
    hints.SetHint(0, "Back", GetTextures(), kGadgetB);
    frame.SetLayer(20000);
    Open(0.75f, 0);
    SetIdleAnimation(1);
}

// Passes the pad input to the menu. In a Dinky game for two players only the player who opened the menu controls it.
void ControlInfoMenu::PollInput() {
    if (!IsOpen()) return;
    int numPads = 1;
    int level = gWorld->setup->level;
    if ((gLevels[level].flags & LEVEL_DINKY_GAME) && level != LEVEL_D_TMPL && gGame->twoPlayers) numPads = 2;
    int numPlayers = 1;
    if ((gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) && gGame->twoPlayers) numPlayers = 2;
    for (int i = 0; i < numPads; i++) {
        if (numPlayers == 2 && gGame->menuDevice != i) continue;
        InputDevice* device = gInput->HasDevice(i) ? gInput->GetPlayerDevice(i) : 0;
        if (!device) continue;
        if (MenuInput__UpPressed(i)) OnUp();
        if (MenuInput__DownPressed(i)) OnDown();
        if (MenuInput__LeftPressed(i)) OnLeft();
        if (MenuInput__RightPressed(i)) OnRight();
        if (MenuInput__CancelPressed(i)) OnCancel();
        if (MenuInput__SelectPressed(i)) OnSelect();
    }
}

void ControlInfoMenu::Update() {
    if (IsOpen()) PollInput();
}

void ControlInfoMenu::OnUp() {}

void ControlInfoMenu::OnDown() {}

void ControlInfoMenu::OnLeft() {}

void ControlInfoMenu::OnRight() {}

// Back to the pause menu.
void ControlInfoMenu::OnCancel() {
    Transition(0.2f, 0);
    gWorld->hud->OpenPauseList();
}

void ControlInfoMenu::OnSelect() {}
