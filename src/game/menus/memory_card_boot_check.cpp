// The memory card check when the game starts, and the text and entries of the message about the state of the card.
#define OWNS_800476C8
#include "game/functions.h"
#include "game/engine.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80404E94;            // the card was just formatted: the menus cannot be left
}

// States of the card that CardResult lacks, from MemoryCard__TranslateCardResult.
enum CardStatus {
    kNoCard = 1,
    kBrokenCard = 3,
    kDamagedCard = 6,               // input or output error
    kWrongEncoding = 9,
    kWrongDevice = 10
};

// Results of the memory card screens.
enum CardMenuResult {
    kContinueWithoutSave = 0x100,
    kResumeGame = 0x128,
    kRetry = 0x201,
    kFormat = 0x202,
    kManageCard = 0x205,
    kDeleteFile = 0x214
};

typedef MemoryCardMenu::Action CardAction;

// MemoryCardMenu with the argument of slot 111, which the implementation in MemoryCardMenu ignores.
struct FormatErrorView : MenuItem {
    virtual void View_v101();
    virtual void View_v102();
    virtual void View_v103();
    virtual void View_v104();
    virtual void View_v105();
    virtual void View_v106();
    virtual void View_v107();
    virtual void View_v108();
    virtual void View_v109();
    virtual void View_v110();
    virtual void ShowFormatError(int status);
};

// Blocks on the card that a save into the slot needs.
static inline int BlocksOfSlot(int slot) { return SaveGame__GetSlotBlocks((char*)(SaveGame*)gGame->saveGame, slot); }

// MemoryCardBootCheck::Setup. As a member it would put the vtable and a copy of the destructor into this file.
extern "C" void MemoryCardBootCheck__Setup(MemoryCardBootCheck* menu) {
    MemoryCardMenu__Setup(menu);
    menu->AddChild(&menu->background);
    menu->AddChild(&menu->title);
    menu->background.Init(menu->GetTextures(), kNoImage, 0, 1, 1);
    float width = GetScreenWidthF();
    menu->background.SetSize(width, GetScreenHeightF());
    menu->background.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    menu->background.SetLayer(-150);
    menu->title.SetScreenPos(0.5f, 0.5f);
    menu->title.SetLineHeight(34.0f);
    menu->title.SetSpacing(-4.0f);
    menu->title.SetLineGap(-8.0f);
    menu->title.SetPivot(0.5f, 0.5f);
    float maxWidth = GetScreenWidthF() * 0.85f;
    menu->title.SetMaxSize(maxWidth, GetScreenHeightF() * 0.85f);
    menu->title.SetWrapWidth(GetScreenWidthF() * 0.85f);
    menu->title.SetJustify(0.5f);
    menu->title.EnsureAnimSet(0);
    menu->done = 0;
    for (unsigned int i = 0; i < gInput->GetNumDevices(); i++) gInput->GetDevice(i)->stickIsDpad = 1;
}

// First action of the task: shows the title for two seconds, then checks that the card has room for a save.
void MemoryCardBootCheck::MemoryCardMenu_v142() {
    S32 files, blocks;
    gEngine->resetBlocked = 1;
    Task__SleepSeconds(0.2f);
    title.anims->scale.x.ClearKeys();
    title.anims->scale.x.SetKey(0.0f, 1.1f);
    title.anims->scale.x.SetKey(0.5f, 1.0f);
    title.anims->scale.x.SetEaseOut(1);
    title.anims->scale.x.Restart(0);
    title.anims->scale.y.ClearKeys();
    title.anims->scale.y.SetKey(0.0f, 1.1f);
    title.anims->scale.y.SetKey(0.5f, 1.0f);
    title.anims->scale.y.SetEaseOut(1);
    title.anims->scale.y.Restart(0);
    title.anims->color.a.ClearKeys();
    title.anims->color.a.SetKey(0.0f, 0.0f);
    title.anims->color.a.SetKey(0.5f, 1.0f);
    title.anims->color.a.SetSmooth(1);
    title.anims->color.a.Restart(0);
    title.SetText("Accessing Memory Card in Slot A, please wait...\n"
                  "Do not remove the Memory Card in Slot A or press the POWER Button.");
    Task__SleepSeconds(2.0f);
    title.anims->color.a.ClearKeys();
    title.anims->color.a.SetKey(0.0f, 1.0f);
    title.anims->color.a.SetKey(0.15f, 0.0f);
    title.anims->color.a.SetSmooth(1);
    title.anims->color.a.Restart(0);
    Task__SleepSeconds(0.25f);
    int status = gMemoryCard->MountSlot(0);
    CEngine* engine = gEngine;
    engine->resetBlocked = 0;
    if (status) {
        ShowCardStatus(status);
        return;
    }
    CGameMgr* game = gGame;
    game->unk_00E0 = 1;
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
    U32 needed = missing * SaveGame__GetSlotBlocks((char*)(SaveGame*)gGame->saveGame, 0);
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
        ((FormatErrorView*)(MenuItem*)this)->ShowFormatError(status);
        return;
    }
    statusPanel.Transition(0.2f, 0);
    ShowStatus("Formatting", "Format Successful");
    Task__SleepSeconds(3.0f);
    statusPanel.Transition(0.2f, 0);
    StartAction((CardAction)&MemoryCardBootCheck::Finish);
    lbl_80404E94 = 1;
}

void MemoryCardBootCheck::Finish() {
    gEngine->resetBlocked = 0;
    Task__SleepSeconds(0.25f);
    done = 1;
}

void MemoryCardBootCheck::MemoryCardMenu_v124() { StartAction((CardAction)&MemoryCardBootCheck::Finish); }

void MemoryCardBootCheck::Leave() { StartAction((CardAction)&MemoryCardBootCheck::Finish); }

// As MemoryCardMenu::SetupCardStatus, but also sets the size of the message.
void MemoryCardBootCheck::SetupCardStatus(int status) {
    int missing = 0;
    int blocks = BlocksOfSlot(gGame->saveGame->slot);
    int blocks0 = BlocksOfSlot(0);
    int blocks1 = BlocksOfSlot(1);
    int allBlocks = blocks0 + blocks1 + BlocksOfSlot(2);
    gEngine->resetBlocked = missing;
    lbl_80404E94 = missing;
    errorList.SetSize(GetScreenWidthF() * 0.83f, GetScreenHeightF() * 0.63f);
    errorList.message.SetWrapWidth(GetScreenWidthF() * 0.78f);
    switch (status) {
    case kNoCard:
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
        gGame->unk_00E0 = missing;
        break;
    case kWrongDevice:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Attention");
        errorList.SetMessage("Wrong Device in Slot A. Please insert a Memory Card.");
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    case kBrokenCard:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Format Now?");
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        cardFormatted = missing;
        errorList.AddItem("Retry", kRetry);
        errorList.AddItem("Format Memory Card", kFormat);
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
    case kWrongEncoding:
        errorList.ClearItems();
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        cardFormatted = missing;
        errorList.AddItem("Format Memory Card", kFormat);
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
    case kDamagedCard:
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
        errorList.AddItem("Delete File", kDeleteFile);
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    }
}

int MemoryCardBootCheck::MemoryCardBootCheck_v151(int v) { return v; }

// Fills errorList with the text and the entries for a state of the card.
void MemoryCardMenu::SetupCardStatus(int status) {
    int formatted = 0;
    int blocks = BlocksOfSlot(gGame->saveGame->slot);
    int blocks0 = BlocksOfSlot(0);
    int blocks1 = BlocksOfSlot(1);
    int allBlocks = blocks0 + blocks1 + BlocksOfSlot(2);
    lbl_80404E94 = formatted;
    switch (status) {
    case kWrongDevice:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Attention");
        errorList.SetMessage("Wrong Device in Slot A. Please insert a Memory Card.");
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.AddItem("Retry", kRetry);
        errorList.SelectItem(kRetry);
        break;
    case kNoCard:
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
    case kBrokenCard:
        errorList.ClearItems();
        errorList.ShowHighlight(1);
        errorList.SetTitle("Format Now?");
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        cardFormatted = formatted;
        errorList.AddItem("Format Memory Card", kFormat);
        errorList.AddItem("Retry", kRetry);
        errorList.AddItem("Continue Without Save", kCancelMenuId);
        errorList.SelectItem(kCancelMenuId);
        break;
    case kWrongEncoding:
        errorList.ClearItems();
        cardFormatted = formatted;
        errorList.SetTitle("Attention");
        errorList.SetMessage("The Memory Card in Slot A is corrupted and needs to be formatted. Do you want to format?");
        errorList.AddItem("Format Memory Card", kFormat);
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
    case kDamagedCard:
        errorList.ClearItems();
        errorList.SetTitle("Attention");
        errorList.SetMessage("The Memory Card in Slot A is damaged and cannot be used.");
        errorList.AddItem("Retry", kRetry);
        if (cardFormatted) {
            if (gWorld->inGame) errorList.AddItem("Continue Without Save", kResumeGame);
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
        errorList.AddItem("Delete File", kDeleteFile);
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
