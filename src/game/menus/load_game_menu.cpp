// The screen for loading a game: its card messages, reading the save slots, picking and loading a game.
#define OWNS_80045630
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"

extern "C" {
void MemoryCardMenu__OnResult(int result, void* arg);
int SaveGame_GetBlocks(SaveGame* save, int slot) asm("SaveGame__GetSlotBlocks");
}

// Results of the memory card functions that CardResult lacks, from MemoryCard__TranslateCardResult.
enum {
    kCardMissing = 1,
    kCardBroken = 3,
    kCardIoError = 6,
    kCardWrongEncoding = 9,
    kCardWrongDevice = 10
};

// Results of the memory card screens.
enum CardMenuResult {
    kContinueWithoutSave = 0x128,
    kCancelReplace = 0x129,
    kContinueCardFull = 0x16A,
    kRetry = 0x201,
    kAskFormat = 0x202,
    kHardReset = 0x205,
    kGame1 = 0x210,
    kGame2 = 0x211,
    kGame3 = 0x212,
    kAskDeleteFile = 0x214
};

static inline PauseMenu* GetHud() { return gWorld->hud; }

// Text and entries of the message about the state of the card. While a level runs the player can go on without
// a save, otherwise the screen is left.
// LoadGameMenu::SetupCardStatus. As a member it would put the vtable and a copy of the destructor into this file.
extern "C" void LoadGameMenu__SetupCardStatus(LoadGameMenu* menu, int status) {
    int blocks = SaveGame_GetBlocks(gGame->saveGame, gGame->saveGame->slot);
    int allBlocks = SaveGame_GetBlocks(gGame->saveGame, 0) + SaveGame_GetBlocks(gGame->saveGame, 1)
                  + SaveGame_GetBlocks(gGame->saveGame, 2);
    menu->MemoryCardMenu::SetupCardStatus(status);
    switch (status) {
    case kCardWrongDevice:
        menu->errorList.ClearItems();
        menu->errorList.ShowHighlight(1);
        menu->errorList.SetTitle("Attention");
        menu->errorList.SetMessage("Wrong Device in Slot A. Please insert a Memory Card.");
        if (gWorld->inGame) menu->errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        else menu->errorList.AddItem("Continue Without Save", kCancelMenuId);
        menu->errorList.AddItem("Retry", kRetry);
        menu->errorList.SelectItem(kRetry);
        break;
    case CARD_NO_FILE:
        menu->errorList.ClearItems();
        menu->errorList.ShowHighlight(1);
        menu->errorList.SetTitle("File Not Found");
        menu->errorList.SetMessage("The Memory Card in Slot A does not have a Tak 2: The Staff of Dreams save game file.");
        if (gWorld->inGame) menu->errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        else menu->errorList.AddItem("Continue Without Loading", kCancelMenuId);
        menu->errorList.AddItem("Retry", kRetry);
        menu->errorList.SelectItem(kRetry);
        break;
    case kCardMissing:
        if (!gWorld->inGame) {
            menu->errorList.ClearItems();
            menu->errorList.ShowHighlight(1);
            menu->errorList.SetTitle("Load Game");
            menu->errorList.SetMessage("No Memory Card found in Slot A.\nDo you wish to retry?");
            menu->errorList.AddItem("Continue Without Save", kCancelMenuId);
            menu->errorList.AddItem("Retry", kRetry);
            menu->errorList.SelectItem(kRetry);
        } else {
            menu->errorList.ClearItems();
            menu->errorList.ShowHighlight(1);
            blocks = SaveGame_GetBlocks(gGame->saveGame, 0);
            menu->errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
            menu->errorList.frame.HideTitleBar();
            menu->errorList.SetTitle("Problem Detected");
            float width = GetScreenWidthF() * 0.7f;
            float height = GetScreenHeightF() * 0.61f;
            menu->errorList.SetSize(width, height);
            menu->errorList.AddItem("Continue Without Save", kContinueWithoutSave);
            menu->errorList.AddItem("Retry", kRetry);
            menu->errorList.SelectItem(kRetry);
        }
        break;
    case kCardBroken:
    case kCardWrongEncoding:
        menu->errorList.ClearItems();
        menu->errorList.ShowHighlight(1);
        menu->errorList.SetTitle("Format Now?");
        menu->errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        menu->cardFormatted = 1;
        menu->errorList.AddItem("Format Memory Card", kAskFormat);
        menu->errorList.AddItem("Retry", kRetry);
        if (gWorld->inGame) {
            menu->errorList.AddItem("Continue Without Save", kContinueWithoutSave);
            menu->errorList.SelectItem(kContinueWithoutSave);
        } else {
            menu->errorList.AddItem("Continue Without Save", kCancelMenuId);
            menu->errorList.SelectItem(kCancelMenuId);
        }
        break;
    case CARD_WRONG_SECTOR_SIZE:
        menu->errorList.ClearItems();
        menu->errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
        menu->errorList.ShowHighlight(1);
        menu->errorList.frame.HideTitleBar();
        if (gWorld->inGame) menu->errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        else menu->errorList.AddItem("Continue Without Loading", kCancelMenuId);
        menu->errorList.AddItem("Retry", kRetry);
        menu->errorList.SelectItem(kRetry);
        break;
    case CARD_DAMAGED_FILE:
        menu->errorList.ClearItems();
        menu->errorList.ShowHighlight(1);
        menu->errorList.SetTitle("Attention");
        menu->errorList.SetMessage("A Tak 2: The Staff of Dreams file on the Memory Card in Slot A is corrupt. This file needs to be deleted.");
        menu->errorList.AddItem("Delete File", kAskDeleteFile);
        if (gWorld->inGame) menu->errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        else menu->errorList.AddItem("Continue Without Loading", kCancelMenuId);
        menu->errorList.AddItem("Try Again", kRetry);
        menu->errorList.SelectItem(kRetry);
        break;
    case CARD_NO_SPACE:
        if (gWorld->inGame) {
            menu->errorList.ClearItems();
            menu->errorList.ShowHighlight(1);
            menu->errorList.AddItem("Retry", kRetry);
            int slots = 3;
            int empty = 0;
            for (int i = 0; i < slots; i++)
                if (gGame->saveGame->slotErrors[i]) empty++;
            if (empty < slots) {
                menu->errorList.SetMessage(CMenuItem__Printf("There is not enough space on the Memory Card in Slot A. In order to save Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Existing files may be loaded and overwritten. Up to 3 files and %d blocks are needed to save 3 games.", blocks, allBlocks));
                menu->errorList.message.SetLineGap(-11.0f);
                menu->errorList.AddItem("Continue", kContinueCardFull);
            } else {
                menu->errorList.SetMessage(CMenuItem__Printf("There is not enough space on the Memory Card in Slot A. In order to save Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Up to 3 files and %d blocks are needed to save 3 games.", blocks, allBlocks));
                menu->errorList.AddItem("Continue Without Save", kContinueCardFull);
            }
            menu->errorList.AddItem("Manage Memory Card", kHardReset);
            menu->errorList.SelectItem(kRetry);
        }
        break;
    case kCardIoError:
        menu->errorList.ClearItems();
        menu->errorList.SetTitle("Attention");
        menu->errorList.SetMessage("The Memory Card in Slot A is damaged and cannot be used.");
        if (gWorld->inGame) menu->errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        else menu->errorList.AddItem("Continue", kCancelMenuId);
        menu->errorList.AddItem("Retry", kRetry);
        menu->errorList.ShowHighlight(1);
        menu->errorList.SelectItem(kRetry);
        break;
    }
}

// First action: reads the save slots and shows the list of games. While a level runs the first empty slot becomes
// the current one and the level goes on, if the card has room for it; the list is only shown when all are used.
void LoadGameMenu::MemoryCardMenu_v142() {
    gEngine->resetBlocked = 1;
    ShowAccessing();
    Task__SleepSeconds(2.0f);
    int error = gMemoryCard->MountSlot(0);
    gEngine->resetBlocked = 0;
    if (error) {
        ShowCardStatus(error);
    } else if ((error = SaveGame__ScanStorageSlots(gGame->saveGame)) != 0 && error != CARD_NO_FILE) {
        ShowCardStatus(error);
    } else {
        accessPanel.Transition(0.2f, 0);
        int empty = 0;
        int first = -1;
        gMemoryCard->MountSlot(0);
        for (int i = 0; i < 3; i++) {
            if (gGame->saveGame->slotErrors[i]) {
                if (first == -1) first = i;
                empty++;
            }
        }
        if (gWorld->inGame) {
            if (empty > 0) {
                gGame->saveGame->slot = first;
                if (SaveGame__CheckSpaceInSlot(gGame->saveGame, first)) ShowCardStatus(CARD_NO_SPACE);
                else CWorld__LeaveLevel_800680E4(gWorld, -1, 0);
            } else {
                PickGameMenu__Setup(&games, 0, 1);
                games.SetTitle("New Game");
                games.games.SetCallback(MemoryCardMenu__OnResult, (int)this);
                MemoryCardMenu_v140();
            }
        } else {
            PickGameMenu__Setup(&games, 0, 1);
            games.SetTitle("Load Game");
            games.games.SetCallback(MemoryCardMenu__OnResult, (int)this);
            MemoryCardMenu_v140();
        }
    }
    Task__Exit();
}

// Action for the picked game: loads it. While a level runs, the slot is only chosen for the next save, and a
// used one needs a confirmation.
void LoadGameMenu::MemoryCardMenu_v144() {
    games.games.GetSelectedId();
    SaveGame__FindLastValidSlot(gGame->saveGame);
    if (gWorld->inGame) games.Transition(0.2f, 0);
    switch (games.games.TakeChoice()) {
    case kGame1: gGame->saveGame->slot = 0; break;
    case kGame2: gGame->saveGame->slot = 1; break;
    case kGame3: gGame->saveGame->slot = 2; break;
    }
    CGameMgr* game = gGame;
    game->saveGame->anyValid = 1;
    SaveGame* save = game->saveGame;
    SaveGame__SelectSlot(save, save->slot);
    if (SaveGame__CheckCardFile(gGame->saveGame)) {
        if (gWorld->inGame) CWorld__LeaveLevel_800680E4(gWorld, -1, 0);
    } else if (gWorld->inGame) {
        GetHud()->OpenMessage(CMenuItem__Printf("Replace Game %d", gGame->saveGame->slot + 1),
                              "Do you want to overwrite this game on the next save?", "Yes", "No",
                              kContinueWithoutSave, kCancelReplace, (PauseMenu::ResultFunction)PauseMenu__ResultCallback, 0, 1);
    } else {
        Sfx__Play2D("menu_select", 1.0f, 0, 0.0f);
        games.Transition(0.2f, 0);
        StartAction(&MemoryCardMenu::MemoryCardMenu_v148);
    }
    Task__Exit();
}

// Loads the picked game and starts its level. The first message stays for 1.5 s, the second one for 1 s.
void LoadGameMenu::MemoryCardMenu_v148() {
    float time = 1.5f;
    ShowStatus("Loading Game", "Please wait...\nDo not remove the Memory Card in Slot A or press the POWER Button.");
    int error = gMemoryCard->MountSlot(0);
    while (time > 0.0f && !error) {
        Task__SleepSteps(0);
        time -= (float)gTime.delta * 0.001f;
        error = gMemoryCard->MountSlot(0);
    }
    lbl_803C64B4.restore = 0;
    error = SaveGame__LoadFromCard(gGame->saveGame);
    if (!error && !(error = gMemoryCard->MountSlot(0))) {
        lbl_803C64B4.restore = 1;
        statusPanel.Transition(0.0f, 0);
        ShowStatus("Loading Game", "Loading Successful!");
        time = 1.0f;
        while (time > 0.0f) {
            Task__SleepSteps(0);
            time -= (float)gTime.delta * 0.001f;
        }
        statusPanel.Transition(0.0f, 0);
        CWorld__FinishForLoadedGame(gWorld);
        return;
    }
    ShowCardStatus(error);
    errorList.SetMessage(CMenuItem__Printf("%s  : %s", "Load Failed", errorList.message.GetText()));
}

void LoadGameMenu::Leave() {
    MemoryCardMenu::Leave();
    gGame->moviePlaying = 0;
    errorList.Transition(0.2f, 0);
    StopTask();
    CWorld__SetupMainMenu(gWorld);
}
