// The display of a level (PauseMenu): health, weapon and rift pieces, the help icon, and the messages for a completed
// objective, an unlocked bonus and a removed memory card.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"
#include "game/inline/helpers.h"

const int kRiftPieceIcon = 0x14;            // item of ItemDisplay__ShowIcon
const int kAutosaveMessage = -5677;         // MenuList::userData tells which message is open, this is kAutosaveBox
const int kContinue = 0x127;                // entry of the message box, kCloseMessageBox in pause_menu_dialogs.cpp

extern "C" {
extern S32 gFinalFightRunning;                    // set by Tlaloc__FinalFightParams
}

static inline void ShowRiftPieces(CAvatar* avatar) {
    int player = avatar->playerIndex;
    int pieces = PersistentData__GetValue(&gGame->persistentData, "riftPieces", "", Level());
    ItemDisplay__ShowIcon(avatar, player, kRiftPieceIcon, pieces, 1);
}

// Shows the health, the picture of the weapon and the rift pieces, then runs every frame until holdTime is over and marks the
// display as expired. The health and the picture go away by themselves.
void PauseMenu::UpdateStatusDisplay() {
    CWorld* world = gWorld;
    CAvatar* avatar = world->GetPlayer(0);
    float left = holdTime - gTime.dt;
    holdTime = left;
    if (left < 0.0f) {
        statusShown = 0;
        statusExpired = 1;
        int level = world->setup->level;
        if (level == LEVEL_ST2RAA || level == LEVEL_ST2RAB || level == LEVEL_ANMLPZZL) ShowRiftPieces(avatar);
        return;
    }
    if (statusShown) return;
    ShowHealth(0);
    if (avatar->heldWeapon == AVATAR_HOLDS_BOLAS) {
        ItemDisplay__ShowPicture(avatar, avatar->playerIndex, 3, 0, 0, 0);
    } else {
        // The levels in which Tak is the dreamshaker, see Avatar__IsDreamShaker.
        int level = Level();
        if (level == LEVEL_HOLOJON || level == LEVEL_ST2MJINT || level == LEVEL_ANMLTMPL || level == LEVEL_ST2RWA ||
            level == LEVEL_ST2RAA || level == LEVEL_ST2RWB || level == LEVEL_ST2RAB || level == LEVEL_ST2RWC ||
            level == LEVEL_ANMLPZZL || level == LEVEL_ST2RR3 || level == LEVEL_DRMFORT ||
            (level == LEVEL_FINAL && !gFinalFightRunning))
            ItemDisplay__ShowPicture(avatar, avatar->playerIndex, 1, 0, 0, 1);
        else
            ItemDisplay__ShowPicture(avatar, avatar->playerIndex, 2, 0, 0, 1);
    }
    int level = Level();
    if (level == LEVEL_ST2RAA || level == LEVEL_ST2RAB || level == LEVEL_ANMLPZZL) ShowRiftPieces(avatar);
    statusShown = 1;
}

// Fades an item in from the given alpha within a second, and out again after the fourth. An inline function would keep
// the address of the item in a register of its own.
#define FADE_IN_AND_OUT(item, from)                     \
    if (item.anims && !guardian) {                      \
        item.anims->ClearAllKeys();                     \
        item.anims->treeColor.a.SetSmooth(1);           \
        item.anims->treeColor.a.SetKey(0.0f, from);     \
        item.anims->treeColor.a.SetKey(1.0f, 1.0f);     \
        item.anims->treeColor.a.SetKey(4.0f, 1.0f);     \
        item.anims->treeColor.a.SetKey(5.0f, 0.0f);     \
        item.anims->treeColor.a.Restart(0);             \
    }

// Shows the health bar for five seconds. If it is not visible, or with force, it is laid out first: at the top in the
// middle, or in the left corner in the guardian state, where it does not fade.
// The bar takes 1 / 1.4 (0.71428573) of its image.
void PauseMenu::ShowHealth(int force) {
    CWorld* world = gWorld;
    CAvatar* avatar = 0;
    if (world->numPlayers) avatar = world->players[0];
    int guardian = 0;
    float alpha = healthFrame.GetAlpha();
    if (avatar->mode == AVATAR_MODE_ROAM) guardian = AvatarModeRoam__GetStateId((AvatarModeRoam*)avatar->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_GUARDIAN;
    if (healthFrame.anims) alpha *= healthFrame.props.treeColor.a;
    if (force) alpha = 0.0f;
    if (alpha == 0.0f) {
        healthFrame.Reset();
        healthFill.Reset();
        healthIcon.Reset();
        if (gLevels[gWorld->setup->level].flags & LEVEL_RIVER) {
            if (gWorld->setup->level == LEVEL_ST1RR1 || gWorld->setup->level == LEVEL_D_KUALIFIER)
                healthIcon.Init(hudTextures, kImageBarrelIcon, 0, 1, 1);
            else
                healthIcon.Init(hudTextures, kImageKayakIcon, 0, 1, 1);
        } else {
            healthIcon.Init(hudTextures, kImageHealthIcon, 0, 1, 1);
        }
        healthFrame.Init(hudTextures, kImageHealthFrame, 0, 1, 1);
        healthFill.Init(hudTextures, kImageHealthFill, 0, 1, 1);
        if (guardian) {
            healthFrame.SetPos(40.0f, 30.0f);
            healthFill.SetPos(40.0f, 30.0f);
            healthIcon.SetPos(healthFrame.GetWidth() + 40.0f + 15.0f, 30.0f);
        } else {
            float x = GetScreenWidthF() * 0.5f - healthFrame.GetWidth() * 0.5f;
            healthFrame.SetPos(x, GetScreenHeightF() * 0.05f);
            x = GetScreenWidthF() * 0.5f - healthFrame.GetWidth() * 0.5f;
            healthFill.SetPos(x, GetScreenHeightF() * 0.05f);
            x = GetScreenWidthF() * 0.5f + healthFrame.GetWidth() * 0.5f + 15.0f;
            healthIcon.SetPos(x, GetScreenHeightF() * 0.05f);
        }
        healthFrame.SetLayer(200);
        healthFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        healthFrame.SetWidth(healthFrame.GetWidth() * 1.4f);
        healthFrame.EnsureAnimSet(0);
        healthFill.SetWidth(healthFill.GetWidth() * 1.4f);
        healthFill.SetClipRect(0.0f, 0.0f, avatar->health / avatar->maxHealth * 0.71428573f, 1.0f);
        healthFill.SetLayer(100);
        if (avatar->health / avatar->maxHealth == 0.0f) healthFill.SetColor(1.0f, 1.0f, 1.0f, 0.0f);
        else healthFill.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        healthFill.EnsureAnimSet(0);
        healthIcon.SetLayer(300);
        healthIcon.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        healthIcon.EnsureAnimSet(0);
        FADE_IN_AND_OUT(healthFrame, 0.1f)
        FADE_IN_AND_OUT(healthFill, 0.1f)
        FADE_IN_AND_OUT(healthIcon, 0.1f)
    } else {
        healthFill.SetClipRect(0.0f, 0.0f, avatar->health / avatar->maxHealth * 0.71428573f, 1.0f);
        FADE_IN_AND_OUT(healthFrame, healthFrame.props.treeColor.a)
        FADE_IN_AND_OUT(healthFill, healthFill.props.treeColor.a)
        FADE_IN_AND_OUT(healthIcon, healthIcon.props.treeColor.a)
    }
}

// Shows the help icon in the top right corner. Rumble and sound come at most once in ten seconds.
void PauseMenu::ShowHelpIcon() {
    if (helpIconShown) return;
    helpIconShown = 1;
    helpIcon.Reset();
    helpIcon.Init(hudTextures, kImageHelpIcon, 0, 1, 1);
    float x = GetScreenWidthF() * 0.8f - 25.0f;
    helpIcon.SetPos(x, GetScreenHeightF() * 0.05f);
    helpIcon.SetScale(0.75f, 0.75f);
    helpIcon.SetLayer(300);
    helpIcon.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    helpIcon.EnsureAnimSet(0);
    helpIcon.anims->ClearAllKeys();
    helpIcon.anims->treeColor.a.SetSmooth(1);
    helpIcon.anims->treeColor.a.SetKey(0.0f, 0.0f);
    helpIcon.anims->treeColor.a.SetKey(0.15f, 0.5f);
    helpIcon.anims->treeColor.a.SetKey(0.3f, 1.0f);
    helpIcon.anims->treeColor.a.Restart(0);
    float now = gTime.prevTime;
    if (now > helpIconTime) {
        helpIconTime = now + 10.0f;
        gInput->GetPlayerDevice(0)->StartRumbleFor(500, 0x150, 0);
        Sfx__Play2D("Help_icon1", 1.0f, 0, 0.0f);
        Sfx__Play2D("Help_icon2", 1.0f, 0, 0.0f);
    }
}

void PauseMenu::HideHelpIcon() {
    helpIconShown = 0;
    helpIcon.Hide();
}

// Not during a cutscene.
void PauseMenu::UpdateStatusUnlessCutscene() {
    if (!(gGame->cutscenePlayer->flags & CUTSCENE_RUNNING)) UpdateStatusDisplay();
}

void PauseMenu::HideStatusDisplay() {
    statusShown = 0;
    healthFrame.Hide();
    healthIcon.Hide();
    healthFill.Hide();
}

// Shows the text for two seconds, then fades it out.
void PauseMenu::ShowObjectiveCompleted() {
    if (gWorld->setup->state != SETUP_LEVEL) return;
    objectiveText.Reset();
    objectiveText.SetText("Objective Completed");
    float x = GetScreenWidthF() * 0.5f;
    objectiveText.SetPos(x, GetScreenHeightF() * 0.8f);
    objectiveText.SetTextStyle(40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    objectiveText.SetPivot(0.5f, 0.5f);
    objectiveText.EnableShadow();
    objectiveText.EnsureAnimSet(0);
    objectiveText.anims->treeColor.a.SetSmooth(1);
    objectiveText.anims->treeColor.a.SetKey(0.0f, 1.0f);
    objectiveText.anims->treeColor.a.SetKey(2.0f, 1.0f);
    objectiveText.anims->treeColor.a.SetKey(5.0f, 0.0f);
    objectiveText.anims->treeColor.a.Restart(0);
}

void PauseMenu::ShowBonusUnlocked() {
    if (gWorld->setup->state != SETUP_LEVEL) return;
    bonusText.Reset();
    bonusText.SetText("Bonus Feature Unlocked");
    float x = GetScreenWidthF() * 0.5f;
    bonusText.SetPos(x, GetScreenHeightF() * 0.9f);
    bonusText.SetTextStyle(20.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    bonusText.SetPivot(0.5f, 0.5f);
    bonusText.EnableShadow();
    bonusText.EnsureAnimSet(0);
    bonusText.anims->treeColor.a.SetSmooth(1);
    bonusText.anims->treeColor.a.SetKey(0.0f, 1.0f);
    bonusText.anims->treeColor.a.SetKey(2.0f, 1.0f);
    bonusText.anims->treeColor.a.SetKey(5.0f, 0.0f);
    bonusText.anims->treeColor.a.Restart(0);
}

static inline void MarkMessage(MenuList* box, int id) { box->userData = (void*)id; }

// Tells that the memory card was removed and pauses the game.
void PauseMenu::ShowAutosaveDisabled() {
    int result = gMemoryCard->MountSlot(0);
    if (result != CARD_NO_CARD) return;
    CGameMgr* game = gGame;
    messageOpen = result;
    game->cardUsable = 0;
    if (messageBox.IsOpen()) return;
    if (gTime.mode == Clock::kPaused) return;
    messageBox.Init(textures, 9, 0, 1, 1);
    float width = GetScreenWidthF() * 0.7f;
    messageBox.SetSize(width, GetScreenHeightF() * 0.575f);
    messageBox.AddItem("Continue", kContinue);
    messageBox.SelectItem(kContinue);
    messageBox.SetScreenPos(0.5f, 0.5f);
    messageBox.SetMessage("Memory Card has been removed from Slot A.  The autosave function has been "
                          "disabled.  To re-activate, save the game manually.");
    messageBox.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    messageBox.SetMessageStyle(32.0f, -4.0f, 0.5f);
    messageBox.SetMessageShadow(1, 255, 2, 2);
    messageBox.message.SetWrapWidth(messageBox.GetWidth() * 0.9f);
    messageBox.SetTitle("Autosave Disabled");
    messageBox.SetTitleStyle(48.0f, -4.0f, 0.5f);
    messageBox.SetTitleShadow(1, 255, 2, 2);
    messageBox.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    messageBox.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    messageBox.Open(0.75f, 0);
    messageBox.SetIdleAnimation(1);
    messageBox.SetLayer(0x6000);
    MarkMessage(&messageBox, kAutosaveMessage);
    CWorld__SetPaused(gWorld, 1, 0, 1);
    messageBox.SetCallback(PauseMenu__ResultCallback, (int)this);
}
