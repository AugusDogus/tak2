// The screen for saving a game: card check, list of the saved games, confirmation, and the save itself. Also autosaves.
#define OWNS_800476C8
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80404E94;            // the card was just formatted: the menus cannot be left
}

// Images in shell\gadgets.dbl.
enum GadgetImage {
    kGadgetPanel = 9,
    kGadgetStick = 0x12,            // pad controls
    kGadgetSelect = 0x17,
    kGadgetBack = 0x18
};

// Results of the memory card screens.
enum CardMenuResult {
    kContinueWithoutSave = 0x100,
    kRetry = 0x201,
    kConfirmOverwrite = 0x208,
    kRefuseOverwrite = 0x209,
    kGame1 = 0x210,
    kGame2 = 0x211,
    kGame3 = 0x212,
    kNewGame = 0x213,
    kConfirmNewSave = 0x215
};

enum { kSaveFailed = 14 };          // status after which the screen says that the data may be corrupted

// Values of DateTime::valid, which is the order of the date here. DateTime::unk_18 is set for a 12 hour clock.
enum DateOrder {
    kYearMonthDay = 0,
    kMonthDayYear = 1,
    kDayMonthYear = 2
};

static inline void StopDialog() {
    StreamQueue__FadeOut(&gSound->dialog, 0.0f);
    StreamQueue__Kill(&gSound->dialog);
}

static inline S32& ErrorOf(S32* slotErrors, int slot) { return slotErrors[slot]; }

// Another entry of the list has the focus: describes that game.
void LoadGameMenu::MemoryCardMenu_v140() {
    int slot = games.games.GetSelectedId();
    if (slot == kNewGame) {
        games.description.SetTitle("New Game");
        games.description.SetMessage("All of your save game locations are in use, so you'll have to delete one if you wish "
                                     "to save your game later.");
        games.descriptionHints.SetTreeColor(1.0f, 1.0f, 1.0f, 0.0f);
        return;
    }
    slot -= kGame1;
    if ((unsigned)slot > 2) return;
    CGameMgr* game = gGame;
    game->saveGame->slot = slot;
    SaveGame__SelectSlot(game->saveGame, game->saveGame->slot);
    if (SaveGame__CheckCardFile(gGame->saveGame)) {
        if (gWorld->inGame) {
            SaveGame__FindLastValidSlot(gGame->saveGame);
            games.description.SetMessage("New adventure");
            games.description.SetTitle("New adventure");
        } else {
            games.description.SetTitle("Empty");
            games.description.SetMessage("No game file to load.");
        }
        games.description.message.SetOffset(0.0f, 0.0f);
        games.descriptionHints.SetTreeColor(1.0f, 1.0f, 1.0f, 0.0f);
        return;
    }
    if (gWorld->inGame) games.description.SetTitle("Game in Progress");
    else games.description.SetTitle("Continue Game");
    SaveRecord record;
    if (!SaveGame__ReadRecordHead(gGame->saveGame, &record)) {
        games.description.SetMessage(gLevels[record.level].title);
        games.description.message.SetOffset(0.0f, -30.0f);
        DateTime date = record.date;
        char time[32];
        int morning;
        if (date.hour < 12) {
            morning = 1;
            if (date.unk_18 && date.hour == 0) date.hour = 12;
        } else {
            morning = 0;
            if (date.unk_18 && date.hour > 12) date.hour -= 12;
        }
        if (date.unk_18) {
            if (morning) sprintf(time, "%02d:%02d:%02d AM", date.hour, date.minute, date.second);
            else sprintf(time, "%02d:%02d:%02d PM", date.hour, date.minute, date.second);
        } else {
            sprintf(time, "%02d:%02d:%02d", date.hour, date.minute, date.second);
        }
        switch (date.valid) {
        case kYearMonthDay:
            games.descriptionHints.SetHint(0, CMenuItem__Printf("%s\n%04d/%02d/%02d", time, date.year, date.month, date.day),
                                           gWorld->hud->textures, kNoImage);
            break;
        case kDayMonthYear:
            games.descriptionHints.SetHint(0, CMenuItem__Printf("%s\n%02d/%02d/%04d", time, date.day, date.month, date.year),
                                           gWorld->hud->textures, kNoImage);
            break;
        case kMonthDayYear:
        default:
            games.descriptionHints.SetHint(0, CMenuItem__Printf("%s\n%02d/%02d/%04d", time, date.month, date.day, date.year),
                                           gWorld->hud->textures, kNoImage);
            break;
        }
        games.descriptionHints.SetHintScale(0, 0.7f, 0.7f);
        games.descriptionHints.SetIconAlpha(0, 0.0f);
        games.descriptionHints.hints[0].label.SetJustify(0.5f);
        if (date.unk_18) games.descriptionHints.SetHintOffset(0, -20.0f, 100.0f);
        else games.descriptionHints.SetHintOffset(0, 0.0f, 100.0f);
    }
    games.descriptionHints.SetTreeColor(1.0f, 1.0f, 1.0f, 1.0f);
}

// First action of the task: checks the card and opens the list of games, or goes straight on to the save when autosaving.
void SaveGameMenu::MemoryCardMenu_v142() {
    if (!gWorld->saveMenuShown) {
        Task__SleepSteps(0);
        gEngine->resetBlocked = 1;
        ShowAccessing();
        Task__SleepSeconds(2.0f);
        int status = gMemoryCard->MountSlot(0);
        gEngine->resetBlocked = 0;
        if (!status) {
            CGameMgr* game = gGame;
            game->unk_00E0 = 1;
            status = SaveGame__ScanStorageSlots(game->saveGame);
            if (status == CARD_OK || status == CARD_NO_FILE) {
                status = gMemoryCard->MountSlot(0);
                if (status == CARD_NO_FILE) status = SaveGame__CheckSpaceInAnySlot((char*)(SaveGame*)gGame->saveGame);
            }
        }
        if (status) {
            ShowCardStatus(status);
            return;
        }
        accessPanel.Transition(0.2f, 0);
        PickGameMenu__Setup(&games, 0, 1);
        games.SetTitle("Save Game");
        games.games.SetCallback(MemoryCardMenu__OnResult, (int)this);
        games.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
        games.backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        MemoryCardMenu_v140();
        StopDialog();
    } else {
        Task__SleepSteps(0);
        gEngine->resetBlocked = 1;
        ShowStatus("", "Autosave in progress");
        Task__SleepSeconds(2.0f);
        int status = gMemoryCard->MountSlot(0);
        gEngine->resetBlocked = 0;
        if (status) {
            ShowStatus("", "PROBLEM:  Autosave failed.");
            gGame->unk_00E0 = 0;
            return;
        }
        CGameMgr* game = gGame;
        game->unk_00E0 = 1;
        status = SaveGame__ScanStorageSlots(game->saveGame);
        if (status == CARD_NO_FILE) {
            SaveGame__GetCardDataSize(gGame->saveGame);
            gMemoryCard->MountSlot(0);
            status = SaveGame__CheckSpaceInAnySlot((char*)(SaveGame*)gGame->saveGame);
            gGame->saveGame->slot = 0;
        }
        if (status) {
            ShowStatus("", "PROBLEM:  Autosave failed.");
            return;
        }
        SaveGame* save = gGame->saveGame;
        ErrorOf(save->slotErrors, save->slot) = 1;
        statusPanel.Transition(0.2f, 0);
        StartAction(&MemoryCardMenu::MemoryCardMenu_v147);
    }
}

// Task action: saves into the chosen slot. While a message is up the card is checked in every frame, so that taking it
// out is noticed.
void SaveGameMenu::MemoryCardMenu_v147() {
    SaveGame* save = gGame->saveGame;
    switch (save->slot + kGame1) {
    case kGame1: save->slot = 0; break;
    case kGame2: save->slot = 1; break;
    case kGame3: save->slot = 2; break;
    }
    gEngine->resetBlocked = 1;
    if (!gWorld->saveMenuShown) {
        float timeLeft = 1.5f;
        ShowAccessing();
        int status = gMemoryCard->MountSlot(0);
        while (timeLeft > 0.0f && !status) {
            Task__SleepSteps(0);
            timeLeft -= (float)gTime.delta * 0.001f;
            status = gMemoryCard->MountSlot(0);
        }
        accessPanel.Transition(0.2f, 0);
        if (!status) {
            status = SaveGame__CheckSpaceInSlot(gGame->saveGame, gGame->saveGame->slot);
            if (!status) {
                timeLeft = 1.5f;
                ShowStatus("Saving Game",
                           "Please wait...\nDo not remove the Memory Card in Slot A or press the POWER Button.");
                status = SaveGame__CheckSpaceInSlot(gGame->saveGame, gGame->saveGame->slot);
                while (timeLeft > 0.0f && !status) {
                    Task__SleepSteps(0);
                    timeLeft -= (float)gTime.delta * 0.001f;
                    status = SaveGame__CheckSpaceInSlot(gGame->saveGame, gGame->saveGame->slot);
                }
                if (!status) {
                    SaveGame__SelectSlot(gGame->saveGame, gGame->saveGame->slot);
                    status = SaveGame__WriteToCard(gGame->saveGame);
                    if (!status) {
                        SaveGame* save = gGame->saveGame;
                        ErrorOf(save->slotErrors, save->slot) = 0;
                    }
                }
            }
        }
        gEngine->resetBlocked = 0;
        statusPanel.Transition(0.2f, 0);
        accessPanel.Transition(0.2f, 0);
        if (status) {
            ShowSaveError(status);
            return;
        }
        StopDialog();
        ShowStatus("Saving Successful!", "Your game has been saved.");
        float width = GetScreenWidthF() * 0.5f;
        statusPanel.SetSize(width, GetScreenHeightF() * 0.33f);
        gEngine->resetBlocked = 1;
        Task__SleepSeconds(3.0f);
        statusPanel.Transition(0.2f, 0);
        CWorld* world = gWorld;
        world->hud->messageOpen = 0;
        CWorld__SetPaused(world, 1, 1, 1);
        gEngine->resetBlocked = 0;
    } else {
        float timeLeft = 1.0f;
        int status = gMemoryCard->MountSlot(0);
        while (timeLeft > 0.0f && !status) {
            Task__SleepSteps(0);
            timeLeft -= (float)gTime.delta * 0.001f;
            status = gMemoryCard->MountSlot(0);
        }
        if (!status) {
            SaveGame__SelectSlot(gGame->saveGame, gGame->saveGame->slot);
            status = SaveGame__WriteToCard(gGame->saveGame);
            SaveGame* save = gGame->saveGame;
            ErrorOf(save->slotErrors, save->slot) = 0;
        }
        gEngine->resetBlocked = 0;
        if (status) {
            ShowStatus("", "PROBLEM:  Autosave failed.");
            gGame->unk_00E0 = 0;
            return;
        }
        ShowStatus("", "Autosave completed.");
        gGame->unk_00E0 = 1;
        Task__SleepSeconds(3.0f);
        statusPanel.Transition(0.2f, 0);
        gWorld->hud->messageOpen = 0;
    }
}

// Task action for the picked game: asks whether to save there.
void SaveGameMenu::MemoryCardMenu_v144() {
    SaveGame* save = gGame->saveGame;
    lbl_80404E94 = 0;
    int slot = save->slot;
    SaveGame__FindLastValidSlot(save);
    games.Transition(0.2f, 0);
    if (gGame->saveGame->anyValid) games.games.GetSelectedId();
    if (!gGame->saveGame->slotErrors[slot]) {
        confirmList.Init(games.GetTextures(), kGadgetPanel, 0, 1, 1);
        confirmList.SetMessage(CMenuItem__Printf("Do you really want to save over Game %d?", slot + 1));
        confirmList.SetMessageStyle(32.0f, -4.0f, 0.5f);
        confirmList.SetTitle(CMenuItem__Printf("Overwrite Game %d?", slot + 1));
        confirmList.AddItem("Yes", kConfirmOverwrite);
        confirmList.AddItem("No", kRefuseOverwrite);
    } else {
        confirmList.Init(games.GetTextures(), kGadgetPanel, 0, 1, 1);
        confirmList.SetMessage(CMenuItem__Printf("Do you really want to save in Game %d?", slot + 1));
        confirmList.SetMessageStyle(32.0f, -4.0f, 0.5f);
        confirmList.SetTitle(CMenuItem__Printf("Save in Game %d?", slot + 1));
        confirmList.AddItem("Yes", kConfirmNewSave);
        confirmList.AddItem("No", kRefuseOverwrite);
    }
    float width = GetScreenWidthF() * 0.7f;
    confirmList.SetSize(width, GetScreenHeightF() * 0.62f);
    confirmList.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    confirmList.SetMessageShadow(1, 0xFF, 2, 2);
    confirmList.ShowHighlight(1);
    confirmList.message.SetWrapWidth(confirmList.GetWidth() * 0.9f);
    confirmList.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    confirmList.SetTitleStyle(48.0f, -4.0f, 0.5f);
    confirmList.SetTitleShadow(1, 0xFF, 2, 2);
    confirmList.SetEntryStyle(48.0f, -4.0f, 0.0f);
    confirmList.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    confirmList.SelectItem(kRefuseOverwrite);
    confirmList.Open(0.75f, 0);
    confirmList.SetIdleAnimation(1);
    confirmList.SetCancelId(kRefuseOverwrite);
    confirmList.SetCallback(MemoryCardMenu__OnResult, (int)this);
    confirmList.SetMargins(8.0f, 8.0f, 0.0f, 48.0f);
    confirmList.hints.SetHint(0, "Move", games.GetTextures(), kGadgetStick);
    confirmList.hints.SetHint(1, "Select", games.GetTextures(), kGadgetSelect);
    confirmList.hints.SetHint(2, "Cancel", games.GetTextures(), kGadgetBack);
    confirmList.hints.SetLabelStyles(32.0f, -4.0f, 0.0f);
    StopDialog();
}

// SaveGameMenu::Leave, back to the game. As a member it would put the vtable and a copy of the destructor into this file.
extern "C" void SaveGameMenu__Leave(SaveGameMenu* menu) {
    int formatted = lbl_80404E94;
    if (formatted) return;
    MemoryCardMenu__Leave(menu);
    menu->errorList.Transition(0.2f, 0);
    gWorld->hud->messageOpen = formatted;
    menu->StopTask();
    CWorld__SetPaused(gWorld, 1, 1, 1);
}

// Another entry of the list has the focus: describes that game.
void SaveGameMenu::MemoryCardMenu_v140() {
    int id = games.games.GetSelectedId();
    CSoundMgr* sound = gSound;
    gGame->saveGame->slot = id - kGame1;
    StreamQueue__FadeOut(&sound->dialog, 0.0f);
    StreamQueue__Kill(&gSound->dialog);
    SaveGame__SelectSlot(gGame->saveGame, gGame->saveGame->slot);
    if (SaveGame__CheckCardFile(gGame->saveGame)) {
        SaveGame__FindLastValidSlot(gGame->saveGame);
        games.description.SetTitle("Empty");
        games.description.SetMessage("This save game location is empty.");
        games.description.message.SetOffset(0.0f, 0.0f);
        games.descriptionHints.SetTreeColor(1.0f, 1.0f, 1.0f, 0.0f);
        return;
    }
    games.description.SetTitle("Saved Game");
    SaveRecord record;
    if (!SaveGame__ReadRecordHead(gGame->saveGame, &record)) {
        games.description.SetMessage(gLevels[record.level].title);
        games.description.message.SetOffset(0.0f, -30.0f);
        DateTime date = record.date;
        char time[16];
        int morning;
        if (date.hour < 12) {
            morning = 1;
            if (date.unk_18 && date.hour == 0) date.hour = 12;
        } else {
            morning = 0;
            if (date.unk_18 && date.hour > 12) date.hour -= 12;
        }
        if (date.unk_18) {
            if (morning) sprintf(time, "%02d:%02d:%02d AM", date.hour, date.minute, date.second);
            else sprintf(time, "%02d:%02d:%02d PM", date.hour, date.minute, date.second);
        } else {
            sprintf(time, "%02d:%02d:%02d", date.hour, date.minute, date.second);
        }
        switch (date.valid) {
        case kYearMonthDay:
            games.descriptionHints.SetHint(0, CMenuItem__Printf("%s\n%04d/%02d/%02d", time, date.year, date.month, date.day),
                                           gWorld->hud->textures, kNoImage);
            break;
        case kDayMonthYear:
            games.descriptionHints.SetHint(0, CMenuItem__Printf("%s\n%02d/%02d/%04d", time, date.day, date.month, date.year),
                                           gWorld->hud->textures, kNoImage);
            break;
        case kMonthDayYear:
        default:
            games.descriptionHints.SetHint(0, CMenuItem__Printf("%s\n%02d/%02d/%04d", time, date.month, date.day, date.year),
                                           gWorld->hud->textures, kNoImage);
            break;
        }
        games.descriptionHints.SetHintScale(0, 0.7f, 0.7f);
        games.descriptionHints.SetIconAlpha(0, 0.0f);
        games.descriptionHints.hints[0].label.SetJustify(0.5f);
        if (date.unk_18) games.descriptionHints.SetHintOffset(0, -20.0f, 100.0f);
        else games.descriptionHints.SetHintOffset(0, 0.0f, 100.0f);
    }
    games.descriptionHints.SetTreeColor(1.0f, 1.0f, 1.0f, 1.0f);
}

void SaveGameMenu::ShowSaveError(int error) {
    ShowCardStatus(error);
    if (error == kSaveFailed) {
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Save Failed!");
        errorList.SetMessage("Saving to the Memory Card in Slot A failed.  Data may be corrupted.");
        errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
    }
}
