// The display of a level (PauseMenu): health, weapon and rift pieces, the help icon, and the messages for a completed
// objective, an unlocked bonus and a removed memory card.
#define OWNS_80058818
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"

// Images of hudTextures.
enum HudImage {
    kImageHealthIcon = 0xD,
    kImageHealthFill = 0xE,
    kImageHealthFrame = 0xF,
    kImageBarrelIcon = 0x10,
    kImageKayakIcon = 0x11,
    kImageHelpIcon = 0x12
};

const int kRiftPieceIcon = 0x14;            // item of ItemDisplay__ShowIcon
const int kAutosaveMessage = -5677;         // MenuList::callbackArg marks which message is open
const int kContinue = 0x127;                // entry of the message box
const int kNoCard = 1;                      // result of MemoryCard::MountSlot

extern "C" {
extern S32 lbl_80404E08;                    // set by Tlaloc__FinalFightParams
void ShowHudPicture(CAvatar* avatar, int player, int image, int count, const char* text, int rotated) asm("ItemDisplay__ShowPicture");
}

static inline int Level() { return gWorld->setup->level; }

static inline void ShowRiftPieces(CAvatar* avatar) {
    int player = avatar->playerIndex;
    int pieces = PersistentData__GetValue(&gGame->persistentData, "riftPieces", "", Level());
    ItemDisplay__ShowIcon(avatar, player, kRiftPieceIcon, pieces, 1);
}

// Runs every frame: shows the health, the picture of the avatar's form and the rift pieces until holdTime is over,
// then hides them.
void PauseMenu::UpdateResults() {
    CWorld* world = gWorld;
    CAvatar* avatar = world->GetPlayer(0);
    float left = holdTime - gTime.dt;
    holdTime = left;
    if (left < 0.0f) {
        resultsDone = 0;
        resultsClosed = 1;
        int level = world->setup->level;
        if (level == LEVEL_ST2RAA || level == LEVEL_ST2RAB || level == LEVEL_ANMLPZZL) ShowRiftPieces(avatar);
        return;
    }
    if (resultsDone) return;
    ShowHealth(0);
    if (avatar->unk_6374 == 1) {
        ShowHudPicture(avatar, avatar->playerIndex, 3, 0, 0, 0);
    } else {
        // The levels in which Tak is the dreamshaker, see Avatar__IsDreamShaker.
        int level = Level();
        if (level == LEVEL_HOLOJON || level == LEVEL_ST2MJINT || level == LEVEL_ANMLTMPL || level == LEVEL_ST2RWA ||
            level == LEVEL_ST2RAA || level == LEVEL_ST2RWB || level == LEVEL_ST2RAB || level == LEVEL_ST2RWC ||
            level == LEVEL_ANMLPZZL || level == LEVEL_ST2RR3 || level == LEVEL_DRMFORT ||
            (level == LEVEL_FINAL && !lbl_80404E08))
            ShowHudPicture(avatar, avatar->playerIndex, 1, 0, 0, 1);
        else
            ShowHudPicture(avatar, avatar->playerIndex, 2, 0, 0, 1);
    }
    int level = Level();
    if (level == LEVEL_ST2RAA || level == LEVEL_ST2RAB || level == LEVEL_ANMLPZZL) ShowRiftPieces(avatar);
    resultsDone = 1;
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
    if (avatar->mode == AVATAR_MODE_ROAM) guardian = AvatarModeRoam__GetStateId(avatar->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_GUARDIAN;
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
void PauseMenu::ShowRecord() {
    if (recordShown) return;
    recordShown = 1;
    recordBanner.Reset();
    recordBanner.Init(hudTextures, kImageHelpIcon, 0, 1, 1);
    float x = GetScreenWidthF() * 0.8f - 25.0f;
    recordBanner.SetPos(x, GetScreenHeightF() * 0.05f);
    recordBanner.SetScale(0.75f, 0.75f);
    recordBanner.SetLayer(300);
    recordBanner.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    recordBanner.EnsureAnimSet(0);
    recordBanner.anims->ClearAllKeys();
    recordBanner.anims->treeColor.a.SetSmooth(1);
    recordBanner.anims->treeColor.a.SetKey(0.0f, 0.0f);
    recordBanner.anims->treeColor.a.SetKey(0.15f, 0.5f);
    recordBanner.anims->treeColor.a.SetKey(0.3f, 1.0f);
    recordBanner.anims->treeColor.a.Restart(0);
    float now = gTime.prevTime;
    if (now > recordTime) {
        recordTime = now + 10.0f;
        gInput->GetPlayerDevice(0)->StartRumbleFor(500, 0x150, 0);
        Sfx__Play2D("Help_icon1", 1.0f, 0, 0.0f);
        Sfx__Play2D("Help_icon2", 1.0f, 0, 0.0f);
    }
}

void PauseMenu::HideRecord() {
    recordShown = 0;
    recordBanner.Hide();
}

// Not during a cutscene.
void PauseMenu::PauseMenu_v120() {
    if (!(gGame->cutscenePlayer->flags & 0x800)) UpdateResults();
}

void PauseMenu::ResetResults() {
    resultsDone = 0;
    healthFrame.Hide();
    healthIcon.Hide();
    healthFill.Hide();
}

// Shows the text for two seconds, then fades it out.
void PauseMenu::ShowObjectiveCompleted() {
    if (gWorld->setup->state != SETUP_LEVEL) return;
    unk_6D124.Reset();
    unk_6D124.SetText("Objective Completed");
    float x = GetScreenWidthF() * 0.5f;
    unk_6D124.SetPos(x, GetScreenHeightF() * 0.8f);
    CTextItem__SetTextStyle(&unk_6D124, 40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    unk_6D124.SetPivot(0.5f, 0.5f);
    unk_6D124.EnableShadow();
    unk_6D124.EnsureAnimSet(0);
    unk_6D124.anims->treeColor.a.SetSmooth(1);
    unk_6D124.anims->treeColor.a.SetKey(0.0f, 1.0f);
    unk_6D124.anims->treeColor.a.SetKey(2.0f, 1.0f);
    unk_6D124.anims->treeColor.a.SetKey(5.0f, 0.0f);
    unk_6D124.anims->treeColor.a.Restart(0);
}

void PauseMenu::ShowBonusUnlocked() {
    if (gWorld->setup->state != SETUP_LEVEL) return;
    unk_6D310.Reset();
    unk_6D310.SetText("Bonus Feature Unlocked");
    float x = GetScreenWidthF() * 0.5f;
    unk_6D310.SetPos(x, GetScreenHeightF() * 0.9f);
    CTextItem__SetTextStyle(&unk_6D310, 20.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    unk_6D310.SetPivot(0.5f, 0.5f);
    unk_6D310.EnableShadow();
    unk_6D310.EnsureAnimSet(0);
    unk_6D310.anims->treeColor.a.SetSmooth(1);
    unk_6D310.anims->treeColor.a.SetKey(0.0f, 1.0f);
    unk_6D310.anims->treeColor.a.SetKey(2.0f, 1.0f);
    unk_6D310.anims->treeColor.a.SetKey(5.0f, 0.0f);
    unk_6D310.anims->treeColor.a.Restart(0);
}

static inline void MarkMessage(MenuList* box, int id) { box->callbackArg = (void*)id; }

// Tells that the memory card was removed and pauses the game.
void PauseMenu::ShowAutosaveDisabled() {
    int result = gMemoryCard->MountSlot(0);
    if (result != kNoCard) return;
    CGameMgr* game = gGame;
    messageOpen = result;
    game->unk_00E0 = 0;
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
    messageBox.SetCallback((ResultFunction)PauseMenu__ResultCallback, (int)this);
}
