// The memory card check when the game starts, and the text and entries of the message about the state of the card.
#include "game/functions.h"
#include "game/engine.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"
#include "game/inline/helpers.h"

typedef MemoryCardMenu::Action CardAction;

// Blocks on the card that a save into the slot needs.
static inline int BlocksOfSlot(int slot) { return SaveGame__GetSlotBlocks(gGame->saveGame, slot); }

void MemoryCardBootCheck::Setup() {
    MemoryCardMenu::Setup();
    AddChild(&background);
    AddChild(&message);
    background.Init(GetTextures(), kNoImage, 0, 1, 1);
    float width = GetScreenWidthF();
    background.SetSize(width, GetScreenHeightF());
    background.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    background.SetLayer(-150);
    message.SetScreenPos(0.5f, 0.5f);
    message.SetLineHeight(34.0f);
    message.SetSpacing(-4.0f);
    message.SetLineGap(-8.0f);
    message.SetPivot(0.5f, 0.5f);
    float maxWidth = GetScreenWidthF() * 0.85f;
    message.SetMaxSize(maxWidth, GetScreenHeightF() * 0.85f);
    message.SetWrapWidth(GetScreenWidthF() * 0.85f);
    message.SetJustify(0.5f);
    message.EnsureAnimSet(0);
    done = 0;
    for (unsigned int i = 0; i < gInput->GetNumDevices(); i++) gInput->GetDevice(i)->stickIsDpad = 1;
}

// First action of the task: shows for two seconds that the card is being read, then checks that the card has room for a save.
void MemoryCardBootCheck::CheckCard() {
    S32 files, blocks;
    gEngine->resetBlocked = 1;
    Task__SleepSeconds(0.2f);
    message.anims->scale.x.ClearKeys();
    message.anims->scale.x.SetKey(0.0f, 1.1f);
    message.anims->scale.x.SetKey(0.5f, 1.0f);
    message.anims->scale.x.SetEaseOut(1);
    message.anims->scale.x.Restart(0);
    message.anims->scale.y.ClearKeys();
    message.anims->scale.y.SetKey(0.0f, 1.1f);
    message.anims->scale.y.SetKey(0.5f, 1.0f);
    message.anims->scale.y.SetEaseOut(1);
    message.anims->scale.y.Restart(0);
    message.anims->color.a.ClearKeys();
    message.anims->color.a.SetKey(0.0f, 0.0f);
    message.anims->color.a.SetKey(0.5f, 1.0f);
    message.anims->color.a.SetSmooth(1);
    message.anims->color.a.Restart(0);
    message.SetText("Accessing Memory Card in Slot A, please wait...\n"
                  "Do not remove the Memory Card in Slot A or press the POWER Button.");
    Task__SleepSeconds(2.0f);
    message.anims->color.a.ClearKeys();
    message.anims->color.a.SetKey(0.0f, 1.0f);
    message.anims->color.a.SetKey(0.15f, 0.0f);
    message.anims->color.a.SetSmooth(1);
    message.anims->color.a.Restart(0);
    Task__SleepSeconds(0.25f);
    int status = gMemoryCard->MountSlot(0);
    CEngine* engine = gEngine;
    engine->resetBlocked = 0;
    if (status) {
        ShowCardStatus(status);
        return;
    }
    CGameMgr* game = gGame;
    game->cardUsable = 1;
    engine->resetBlocked = 1;
    status = SaveGame__ScanStorageSlots(game->saveGame);
    if (status != CARD_OK && status != CARD_NO_FILE) {
        ShowCardStatus(status);
        return;
    }
    gMemoryCard->MountSlot(0);
    int missing = 0;
    for (int i = 0; i < 3; i++) {
        if (gGame->saveGame->slotErrors[i]) missing++;
    }
    if (missing == 3) missing = 1;
    U32 needed = missing * SaveGame__GetSlotBlocks(gGame->saveGame, 0);
    gMemoryCard->GetFreeSpaceInSlot(0, &files, &blocks);
    if ((U32)files < (U32)missing || (U32)blocks < needed) {
        ShowCardStatus(CARD_NO_SPACE);
        return;
    }
    StartAction((CardAction)&MemoryCardBootCheck::Finish);
}

void MemoryCardBootCheck::FormatCard() {
    gEngine->resetBlocked = 1;
    ShowStatus("Formatting", "Please wait...\nDo not remove the Memory Card in Slot A or press the POWER Button.");
    Task__SleepSeconds(1.0f);
    int status = gMemoryCard->Format();
    gEngine->resetBlocked = 0;
    if (status != CARD_OK && status != CARD_NO_FILE) {
        ((CardErrorMenu*)this)->ShowFormatError(status);
        return;
    }
    statusPanel.Transition(0.2f, 0);
    ShowStatus("Formatting", "Format Successful");
    Task__SleepSeconds(3.0f);
    statusPanel.Transition(0.2f, 0);
    StartAction((CardAction)&MemoryCardBootCheck::Finish);
    gCardJustFormatted = 1;
}

void MemoryCardBootCheck::Finish() {
    gEngine->resetBlocked = 0;
    Task__SleepSeconds(0.25f);
    done = 1;
}

void MemoryCardBootCheck::ContinueWithoutSave() { StartAction((CardAction)&MemoryCardBootCheck::Finish); }

void MemoryCardBootCheck::Leave() { StartAction((CardAction)&MemoryCardBootCheck::Finish); }

// As MemoryCardMenu::SetupCardStatus, but also sets the size of the message, and most of the entries that go on without a save have
// the id kContinueWithoutSave.
void MemoryCardBootCheck::SetupCardStatus(int status) {
    int missing = 0;
    int blocks = BlocksOfSlot(gGame->saveGame->slot);
    int blocks0 = BlocksOfSlot(0);
    int blocks1 = BlocksOfSlot(1);
    int allBlocks = blocks0 + blocks1 + BlocksOfSlot(2);
    gEngine->resetBlocked = missing;
    gCardJustFormatted = missing;
    errorList.SetSize(GetScreenWidthF() * 0.83f, GetScreenHeightF() * 0.63f);
    errorList.message.SetWrapWidth(GetScreenWidthF() * 0.78f);
    switch (status) {
    case CARD_NO_CARD:
        errorList.ClearItems();
        errorList.SetSize(GetScreenWidthF() * 0.46f, GetScreenHeightF() * 0.575f);
        errorList.message.SetWrapWidth(GetScreenWidthF() * 0.34f);
        errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        errorList.ShowHighlight(1);
        blocks = BlocksOfSlot(0);
        errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
        errorList.frame.HideTitleBar();
        gGame->cardUsable = missing;
        break;
    case CARD_WRONG_DEVICE:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Attention");
        errorList.SetMessage("Wrong Device in Slot A. Please insert a Memory Card.");
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    case CARD_BROKEN:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Format Now?");
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        recheckAfterFormat = missing;
        errorList.AddItem("Retry", kRetry);
        errorList.AddItem("Format Memory Card", kAskFormat);
        errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        errorList.SelectItem(kContinueWithoutSave);
        break;
    case CARD_NO_SPACE: {
        errorList.ClearItems();
        errorList.AddItem("Retry", kRetry);
        SaveGame__ScanStorageSlots(gGame->saveGame);
        for (int i = 0; i < 3; i++)
            if (gGame->saveGame->slotErrors[i] != 0) missing++;
        if (missing < 3) {
            errorList.SetMessage(CMenuItem__Printf("There is not enough space on the Memory Card in Slot A. In order to save "
                                                  "Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Existing "
                                                  "files may be loaded and overwritten. Up to 3 files and %d blocks are needed "
                                                  "to save 3 games.", blocks, allBlocks));
            errorList.message.SetLineGap(-11.0f);
            errorList.AddItem("Continue", kContinueWithoutSave);
        } else {
            errorList.SetMessage(CMenuItem__Printf("There is not enough space on the Memory Card in Slot A. In order to save "
                                                  "Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Up to 3 "
                                                  "files and %d blocks are needed to save 3 games.", blocks, allBlocks));
            errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        }
        errorList.AddItem("Manage Memory Card", kManageCard);
        errorList.ShowHighlight(1);
        errorList.SelectItem(kRetry);
        errorList.frame.HideTitleBar();
        break;
    }
    case CARD_WRONG_SECTOR_SIZE:
        errorList.ClearItems();
        errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
        errorList.frame.HideTitleBar();
        errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        errorList.AddItem("Retry", kRetry);
        errorList.ShowHighlight(1);
        errorList.SelectItem(kRetry);
        break;
    case CARD_WRONG_ENCODING:
        errorList.ClearItems();
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        recheckAfterFormat = missing;
        errorList.AddItem("Format Memory Card", kAskFormat);
        errorList.ShowHighlight(1);
        errorList.AddItem("Retry", kRetry);
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.SelectItem(kCancelMenuId);
        break;
    default:
        errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        errorList.AddItem("Retry", kRetry);
        errorList.ShowHighlight(1);
        errorList.frame.HideTitleBar();
        errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
        break;
    case CARD_IO_ERROR:
        errorList.ClearItems();
        errorList.SetTitle("Attention");
        errorList.SetMessage("The Memory Card in Slot A is damaged and cannot be used.");
        errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        errorList.AddItem("Retry", kRetry);
        errorList.ShowHighlight(1);
        errorList.SelectItem(kRetry);
        break;
    case CARD_DAMAGED_FILE:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Attention");
        errorList.SetMessage("A Tak 2: The Staff of Dreams file on the Memory Card in Slot A is corrupt. "
                             "This file needs to be deleted.");
        errorList.AddItem("Delete File", kAskDeleteFile);
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    }
}

int MemoryCardBootCheck::ReturnsArgument(int v) { return v; }

// Fills errorList with the text and the entries for a state of the card.
void MemoryCardMenu::SetupCardStatus(int status) {
    int formatted = 0;
    int blocks = BlocksOfSlot(gGame->saveGame->slot);
    int blocks0 = BlocksOfSlot(0);
    int blocks1 = BlocksOfSlot(1);
    int allBlocks = blocks0 + blocks1 + BlocksOfSlot(2);
    gCardJustFormatted = formatted;
    switch (status) {
    case CARD_WRONG_DEVICE:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Attention");
        errorList.SetMessage("Wrong Device in Slot A. Please insert a Memory Card.");
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    case CARD_NO_CARD:
    case CARD_WRONG_SECTOR_SIZE:
        blocks = BlocksOfSlot(0);
        errorList.ClearItems();
        errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
        errorList.frame.HideTitleBar();
        errorList.AddItem("Retry", kRetry);
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.SelectItem(kRetry);
        errorList.ShowHighlight(1);
        break;
    case CARD_NO_FILE:
        errorList.ClearItems();
        errorList.SetTitle("File Not Found");
        errorList.SetMessage("The Memory Card in Slot A does not have a Tak 2: The Staff of Dreams save game file.");
        break;
    case CARD_BROKEN:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Format Now?");
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        recheckAfterFormat = formatted;
        errorList.AddItem("Format Memory Card", kAskFormat);
        errorList.AddItem("Retry", kRetry);
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.SelectItem(kCancelMenuId);
        break;
    case CARD_WRONG_ENCODING:
        errorList.ClearItems();
        recheckAfterFormat = formatted;
        errorList.SetTitle("Attention");
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        errorList.AddItem("Format Memory Card", kAskFormat);
        errorList.ShowHighlight(1);
        errorList.AddItem("Retry", kRetry);
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.SelectItem(kCancelMenuId);
        break;
    case CARD_NO_SPACE:
    case CARD_NO_ENTRY: {
        int missing = 0;
        int slots = 3;
        errorList.ClearItems();
        errorList.SetTitle("Not Enough Free Space");
        errorList.AddItem("Retry", kRetry);
        SaveGame__ScanStorageSlots(gGame->saveGame);
        for (int i = 0; i < 3; i++)
            if (gGame->saveGame->slotErrors[i] != 0) missing++;
        if (missing < slots) {
            errorList.SetMessage(CMenuItem__Printf("There is not enough space on the Memory Card in Slot A. In order to save "
                                                  "Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Existing "
                                                  "files may be loaded and overwritten. Up to 3 files and %d blocks are needed "
                                                  "to save 3 games.", blocks, allBlocks));
            errorList.message.SetLineGap(-11.0f);
        } else {
            errorList.SetMessage(CMenuItem__Printf("There is not enough space on the Memory Card in Slot A. In order to save "
                                                  "Tak 2: The Staff of Dreams, 1 file and %d blocks are required.  Up to 3 "
                                                  "files and %d blocks are needed to save 3 games.", blocks, allBlocks));
        }
        errorList.AddItem("Continue Without Save", kContinueWithoutSave);
        errorList.ShowHighlight(1);
        errorList.SelectItem(kRetry);
        break;
    }
    case CARD_IO_ERROR:
        errorList.ClearItems();
        errorList.SetTitle("Attention");
        errorList.SetMessage("The Memory Card in Slot A is damaged and cannot be used.");
        errorList.AddItem("Retry", kRetry);
        if (recheckAfterFormat) {
            if (gWorld->isNewAdventure) errorList.AddItem("Continue Without Save", kStartWithoutSave);
            else errorList.AddItem("Continue Without Save", kCancelMenuId);
        } else {
            errorList.AddItem("Continue Without Save", kCancelMenuId);
        }
        errorList.ShowHighlight(1);
        errorList.SelectItem(kRetry);
        break;
    case CARD_DAMAGED_FILE:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Attention");
        errorList.SetMessage("A Tak 2: The Staff of Dreams file on the Memory Card in Slot A is corrupt. "
                             "This file needs to be deleted.");
        errorList.AddItem("Delete File", kAskDeleteFile);
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    default:
        errorList.frame.HideTitleBar();
        errorList.SetMessage(CMenuItem__Printf("No Memory Card found in Slot A.", blocks, allBlocks));
        break;
    }
}
