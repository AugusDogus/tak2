// The screen for loading a game, and for choosing the save slot of a new one: its card messages, reading the save slots,
// picking and loading a game.
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"

extern "C" {
int SaveGame_GetBlocks(SaveGame* save, int slot) asm("SaveGame__GetSlotBlocks");
}

static inline PauseMenu* GetHud() { return gWorld->hud; }

// Text and entries of the message about the state of the card. For a new adventure
// (CWorld::isNewAdventure) the player can go on without a save, otherwise the screen is left.
void LoadGameMenu::SetupCardStatus(int status) {
    int blocks = SaveGame_GetBlocks(gGame->saveGame, gGame->saveGame->slot);
    int allBlocks = SaveGame_GetBlocks(gGame->saveGame, 0) + SaveGame_GetBlocks(gGame->saveGame, 1)
                  + SaveGame_GetBlocks(gGame->saveGame, 2);
    MemoryCardMenu::SetupCardStatus(status);
    switch (status) {
    case CARD_WRONG_DEVICE:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Attention");
        errorList.SetMessage("Wrong Device in Slot A. Please insert a Memory Card.");
        if (gWorld->isNewAdventure) errorList.AddItem("Continue Without Save", kStartWithoutSave);
        else errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    case CARD_NO_FILE:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("File Not Found");
        errorList.SetMessage("The Memory Card in Slot A does not have a Tak 2: The Staff of Dreams save game file.");
        if (gWorld->isNewAdventure) errorList.AddItem("Continue Without Save", kStartWithoutSave);
        else errorList.AddItem("Continue Without Loading", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    case CARD_NO_CARD:
        if (!gWorld->isNewAdventure) {
            errorList.ClearItems();
            errorList.ShowHighlight(1);
            errorList.SetTitle("Load Game");
            errorList.SetMessage("No Memory Card found in Slot A.\nDo you wish to retry?");
            errorList.AddItem("Continue Without Save", kCancelMenuId);
            errorList.AddItem("Retry", kRetry);
            errorList.SelectItem(kRetry);
        } else {
            errorList.ClearItems();
            errorList.ShowHighlight(1);
            blocks = SaveGame_GetBlocks(gGame->saveGame, 0);
            errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
            errorList.frame.HideTitleBar();
            errorList.SetTitle("Problem Detected");
            float width = GetScreenWidthF() * 0.7f;
            float height = GetScreenHeightF() * 0.61f;
            errorList.SetSize(width, height);
            errorList.AddItem("Continue Without Save", kStartWithoutSave);
            errorList.AddItem("Retry", kRetry);
            errorList.SelectItem(kRetry);
        }
        break;
    case CARD_BROKEN:
    case CARD_WRONG_ENCODING:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Format Now?");
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        cardFormatted = 1;
        errorList.AddItem("Format Memory Card", kAskFormat);
        errorList.AddItem("Retry", kRetry);
        if (gWorld->isNewAdventure) {
            errorList.AddItem("Continue Without Save", kStartWithoutSave);
            errorList.SelectItem(kStartWithoutSave);
        } else {
            errorList.AddItem("Continue Without Save", kCancelMenuId);
            errorList.SelectItem(kCancelMenuId);
        }
        break;
    case CARD_WRONG_SECTOR_SIZE:
        errorList.ClearItems();
        errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
        errorList.ShowHighlight(1);
        errorList.frame.HideTitleBar();
        if (gWorld->isNewAdventure) errorList.AddItem("Continue Without Save", kStartWithoutSave);
        else errorList.AddItem("Continue Without Loading", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    case CARD_DAMAGED_FILE:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Attention");
        errorList.SetMessage("A Tak 2: The Staff of Dreams file on the Memory Card in Slot A is corrupt. This file needs to be deleted.");
        errorList.AddItem("Delete File", kAskDeleteFile);
        if (gWorld->isNewAdventure) errorList.AddItem("Continue Without Save", kStartWithoutSave);
        else errorList.AddItem("Continue Without Loading", kCancelMenuId);
        errorList.AddItem("Try Again", kRetry);
        errorList.SelectItem(kRetry);
        break;
    case CARD_NO_SPACE:
        if (gWorld->isNewAdventure) {
            errorList.ClearItems();
            errorList.ShowHighlight(1);
            errorList.AddItem("Retry", kRetry);
            int slots = 3;
            int empty = 0;
            for (int i = 0; i < slots; i++)
                if (gGame->saveGame->slotErrors[i]) empty++;
            if (empty < slots) {
                errorList.SetMessage(CMenuItem__Printf("There is not enough space on the Memory Card in Slot A. In order to save Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Existing files may be loaded and overwritten. Up to 3 files and %d blocks are needed to save 3 games.", blocks, allBlocks));
                errorList.message.SetLineGap(-11.0f);
                errorList.AddItem("Continue", kStartCardFull);
            } else {
                errorList.SetMessage(CMenuItem__Printf("There is not enough space on the Memory Card in Slot A. In order to save Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Up to 3 files and %d blocks are needed to save 3 games.", blocks, allBlocks));
                errorList.AddItem("Continue Without Save", kStartCardFull);
            }
            errorList.AddItem("Manage Memory Card", kManageCard);
            errorList.SelectItem(kRetry);
        }
        break;
    case CARD_IO_ERROR:
        errorList.ClearItems();
        errorList.SetTitle("Attention");
        errorList.SetMessage("The Memory Card in Slot A is damaged and cannot be used.");
        if (gWorld->isNewAdventure) errorList.AddItem("Continue Without Save", kStartWithoutSave);
        else errorList.AddItem("Continue", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.ShowHighlight(1);
        errorList.SelectItem(kRetry);
        break;
    }
}

// First action: reads the save slots and shows the list of games. A new adventure starts at once with the first empty
// slot, if the card has room for it; its list is only shown when all slots are used.
void LoadGameMenu::CheckCard() {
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
        if (gWorld->isNewAdventure) {
            if (empty > 0) {
                gGame->saveGame->slot = first;
                if (SaveGame__CheckSpaceInSlot(gGame->saveGame, first)) ShowCardStatus(CARD_NO_SPACE);
                else CWorld__ChangeLevel(gWorld, -1, 0);
            } else {
                PickGameMenu__Setup(&games, 0, 1);
                games.SetTitle("New Game");
                games.games.SetCallback(MemoryCardMenu__OnResult, (int)this);
                DescribeGame();
            }
        } else {
            PickGameMenu__Setup(&games, 0, 1);
            games.SetTitle("Load Game");
            games.games.SetCallback(MemoryCardMenu__OnResult, (int)this);
            DescribeGame();
        }
    }
    Task__Exit();
}

// Action for the picked game: loads it. For a new adventure the slot is only chosen for the next save, and a used one
// needs a confirmation.
void LoadGameMenu::UsePickedGame() {
    games.games.GetSelectedId();
    SaveGame__FindLastValidSlot(gGame->saveGame);
    if (gWorld->isNewAdventure) games.Transition(0.2f, 0);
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
        if (gWorld->isNewAdventure) CWorld__ChangeLevel(gWorld, -1, 0);
    } else if (gWorld->isNewAdventure) {
        GetHud()->OpenMessage(CMenuItem__Printf("Replace Game %d", gGame->saveGame->slot + 1),
                              "Do you want to overwrite this game on the next save?", "Yes", "No",
                              kStartWithoutSave, kShowLoadMenu, (PauseMenu::ResultFunction)PauseMenu__ResultCallback, 0, 1);
    } else {
        Sfx__Play2D("menu_select", 1.0f, 0, 0.0f);
        games.Transition(0.2f, 0);
        StartAction(&MemoryCardMenu::LoadGame);
    }
    Task__Exit();
}

// Loads the picked game and starts its level. The first message stays for 1.5 s, the second one for 1 s.
void LoadGameMenu::LoadGame() {
    float time = 1.5f;
    ShowStatus("Loading Game", "Please wait...\nDo not remove the Memory Card in Slot A or press the POWER Button.");
    int error = gMemoryCard->MountSlot(0);
    while (time > 0.0f && !error) {
        Task__SleepSteps(0);
        time -= (float)gTime.delta * 0.001f;
        error = gMemoryCard->MountSlot(0);
    }
    gLevelRequest.restore = 0;
    error = SaveGame__LoadFromCard(gGame->saveGame);
    if (!error && !(error = gMemoryCard->MountSlot(0))) {
        gLevelRequest.restore = 1;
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
