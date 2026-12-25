// The memory card screens: input, the task that runs their actions, the actions that format the card and delete games, and the results of their dialogs.
#define OWNS_80045630
#include "game/functions.h"
#include "game/engine.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80404E94;            // the card was just formatted: the menus cannot be left
extern S32 lbl_80404E84;            // the player went on without a save because the card is full
extern void* lbl_80405F20;          // the running task

void MemoryCardMenu__OnResult(int result, void* arg);
void MemoryCardMenu__RunTask();
void MemoryCardMenu__OnTaskExit(int task);

void* Task_Start(void (*run)(), void (*onExit)(int task), int, int, int, int, int) asm("Task__Create");
void SaveGame_SetSlotError(SaveGame* save, int slot, int error) asm("SaveGame__SetSlotError");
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
    kOk = 0x100,
    kContinueWithoutSave = 0x128,
    kContinueCardFull = 0x16A,
    kShowGames = 0x180,
    kRetry = 0x201,
    kAskFormat = 0x202,
    kConfirmFormat = 0x203,
    kRefuseFormat = 0x204,
    kHardReset = 0x205,
    kConfirmDelete = 0x206,
    kRefuseDelete = 0x207,
    kConfirmOverwrite = 0x208,
    kRefuseOverwrite = 0x209,
    kGame1 = 0x210,
    kGame2 = 0x211,
    kGame3 = 0x212,
    kNewGame = 0x213,
    kAskDeleteFile = 0x214,
    kConfirmNewSave = 0x215,
    kResult216 = 0x216,
    kResult217 = 0x217
};

// MemoryCardMenu with the parameter that slot 111 is called with here.
struct CardErrorMenu : MenuItem {
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void ShowError(int error);      // slot 111
};

static inline InputDevice* GetPlayerPad(int player) {
    if (gInput->HasDevice(player)) return gInput->GetPlayerDevice(player);
    return 0;
}

static inline void StartNewGame(CWorld* world) {
    gGame->saveGame->anyValid = 0;
    CWorld__NewGame(world, 1);
}

void MemoryCardMenu::PickNewGame() {
    games.Transition(0.2f, 0);
    StartNewGame(gWorld);
}

void MemoryCardMenu::MemoryCardMenu_v140() {}

void MemoryCardMenu::MemoryCardMenu_v141() {}

// Starts a task that runs the action, or the first action of the screen if it is null.
void MemoryCardMenu::StartAction(Action a) {
    StopTask();
    if (!a) action = &MemoryCardMenu::MemoryCardMenu_v142;
    else action = a;
    task = Task_Start(MemoryCardMenu__RunTask, MemoryCardMenu__OnTaskExit, 0, 0, 0x10000, 0x10000, 3);
}

void MemoryCardMenu::StopTask() {
    if (task) Task__Kill(task);
    task = 0;
}

// Hands the buttons of the first pad to the open list. Y on a used game asks whether to delete it.
// When the card is taken out the check starts again.
void MemoryCardMenu::Update() {
    InputDevice* pad = GetPlayerPad(0);
    if (!pad) return;
    MenuList* list = 0;
    if (errorList.IsOpen()) list = &errorList;
    if (games.IsOpen()) list = &games.games;
    if (confirmList.IsOpen()) list = &confirmList;
    if (!list) return;
    int oldGame = games.games.GetSelectedId();
    if (MenuInput__UpPressed(0)) {
        Sfx__Play2D("menu_up", 1.0f, 0, 2.0f);
        list->OnUp();
    }
    if (MenuInput__DownPressed(0)) {
        Sfx__Play2D("menu_down", 1.0f, 0, 2.0f);
        list->OnDown();
    }
    if (MenuInput__LeftPressed(0)) list->OnLeft();
    if (MenuInput__RightPressed(0)) list->OnRight();
    if (MenuInput__SelectPressed(0)) list->OnSelect();
    if (MenuInput__CancelPressed(0)) {
        list->OnCancel();
        return;
    }
    if (list == &games.games && pad->IsPressed(PADKEY_Y)) {
        int slot = list->MenuList::GetSelectedId() - kGame1;
        if (!gGame->saveGame->slotErrors[slot] && slot <= 2) {
            games.Transition(0.2f, 0);
            confirmList.Init(games.GetTextures(), kGadgetPanel, 0, 1, 1);
            confirmList.SetMessage(CMenuItem__Printf("Do you really want to delete Game %d?", slot + 1));
            confirmList.message.SetWrapWidth(confirmList.GetWidth() * 0.8f);
            confirmList.SetMessageStyle(32.0f, -4.0f, 0.5f);
            confirmList.SetMessageShadow(1, 0xFF, 2, 2);
            confirmList.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
            confirmList.SetTitle(CMenuItem__Printf("Delete Game %d", slot + 1));
            confirmList.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
            confirmList.SetTitleStyle(48.0f, -4.0f, 0.5f);
            confirmList.SetTitleShadow(1, 0xFF, 2, 2);
            confirmList.SetEntryStyle(48.0f, -4.0f, 0.0f);
            confirmList.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
            confirmList.AddItem("Yes", kConfirmDelete);
            confirmList.AddItem("No", kRefuseDelete);
            confirmList.SelectItem(kRefuseDelete);
            confirmList.ShowHighlight(1);
            confirmList.Open(0.75f, 0);
            confirmList.SetIdleAnimation(1);
            confirmList.SetLayer(0xF000);
            confirmList.SetCancelId(kRefuseDelete);
            confirmList.SetCallback(MemoryCardMenu__OnResult, (int)this);
            confirmList.SetMargins(8.0f, 8.0f, 0.0f, 48.0f);
            confirmList.hints.SetHint(0, "Move", games.GetTextures(), kGadgetStick);
            confirmList.hints.SetHint(1, "Select", games.GetTextures(), kGadgetSelect);
            confirmList.hints.SetHint(2, "Cancel", games.GetTextures(), kGadgetBack);
            confirmList.hints.SetLabelStyles(32.0f, -4.0f, 0.0f);
        }
    }
    int empty = gMemoryCard->IsEmpty();
    if (empty == 1 && cardStatus == 0) {
        if (list == &games.games || list == &errorList) {
            list->Choose(kRetry);
        } else if (list == &confirmList) {
            list->Choose(kRefuseDelete);
            list->Choose(kRetry);
        }
    }
    cardStatus = empty;
    if (oldGame != games.games.GetSelectedId()) MemoryCardMenu_v140();
    if (MenuInput__SelectPressed(0)) list->OnSelect();
}

void MemoryCardMenu::MemoryCardMenu_v142() {}

void MemoryCardMenu::FormatCard() {
    gEngine->resetBlocked = 1;
    ShowStatus("Formatting", "Please wait...\nDo not remove the Memory Card in Slot A or press the POWER Button.");
    Task__SleepSeconds(1.0f);
    int error = gMemoryCard->Format();
    gEngine->resetBlocked = 0;
    if (error && error != CARD_NO_FILE) {
        ((CardErrorMenu*)this)->ShowError(error);
        return;
    }
    statusPanel.Transition(0.2f, 0);
    ShowStatus("Formatting", "Format Successful");
    Task__SleepSeconds(3.0f);
    statusPanel.Transition(0.2f, 0);
    if (cardFormatted) {
        if (games.IsOpen()) games.Transition(0.2f, 0);
        StartFirstAction();
    } else {
        gGame->saveGame->slot = 0;
        StartAction(&MemoryCardMenu::MemoryCardMenu_v147);
    }
    if (!cardFormatted) lbl_80404E94 = 1;
}

void MemoryCardMenu::MemoryCardMenu_v147() {}

void MemoryCardMenu::MemoryCardMenu_v148() {}

void MemoryCardMenu::MemoryCardMenu_v144() {}

// Deletes the selected game: marks its slot as empty and writes the file again. The message stays for 2.75 s.
void MemoryCardMenu::DeleteGame() {
    gEngine->resetBlocked = 1;
    ShowStatus("Deleting Game", "Please wait...\nDo not remove the Memory Card in Slot A or press the POWER Button.");
    int error = gMemoryCard->MountSlot(0);
    float time = 0.0f;
    while (!error) {
        Task__SleepSteps(0);
        time += (float)gTime.delta * 0.001f;
        if (!(time <= 2.75f)) break;
        error = gMemoryCard->IsEmpty();
    }
    SaveGame* save = gGame->saveGame;
    if (!error) {
        SaveGame_SetSlotError(save, games.games.GetSelectedId() - kGame1, 1);
        error = SaveGame__WriteToCard(gGame->saveGame);
        gGame->saveGame->anyValid = 0;
    }
    gEngine->resetBlocked = 0;
    if (error) {
        MemoryCardMenu_v112(error);
        return;
    }
    statusPanel.Transition(0.2f, 0);
    games.games.RemoveItem(kNewGame);
    MemoryCardMenu_v118();
    games.Open(0.75f, 0);
}

// Deletes the whole file with all three games. The message stays for 4 s.
void MemoryCardMenu::DeleteGameFile() {
    ShowStatus("Deleting File", "The Tak 2: The Staff of Dreams file is being deleted. Do not remove the Memory Card in Slot A or press the POWER Button.");
    gEngine->resetBlocked = 1;
    int error = gMemoryCard->MountSlot(0);
    if (error) {
        ShowCardStatus(error);
        return;
    }
    float time = 0.0f;
    while (!error) {
        Task__SleepSteps(0);
        time += (float)gTime.delta * 0.001f;
        if (!(time <= 4.0f)) break;
        error = gMemoryCard->IsSlotEmpty(0);
    }
    SaveGame* save = gGame->saveGame;
    SaveGame__SetAnyValid(save, 0);
    for (int i = 0; i <= 2; i++) SaveGame__MarkSlotInvalid(save, i);
    if (!error) {
        save = gGame->saveGame;
        SaveGame__SetAnyValid(save, 0);
        for (int i = 0; i <= 2; i++) SaveGame__MarkSlotInvalid(save, i);
        save->anyValid = 0;
        error = gMemoryCard->DeleteFile();
    }
    gEngine->resetBlocked = 0;
    statusPanel.Transition(0.2f, 0);
    accessPanel.Transition(0.2f, 0);
    if (error) MemoryCardMenu_v112(error);
    else StartFirstAction();
}

// Result of any list of a memory card screen (arg).
extern "C" void MemoryCardMenu__OnResult(int result, void* arg) {
    MemoryCardMenu* menu = (MemoryCardMenu*)arg;
    if (!menu) return;
    menu->errorList.Transition(0.2f, 0);
    switch (result) {
    case kContinueWithoutSave:
        gWorld->hud->CloseMessage();
        gGame->setup.unk_24 = 2;
        CWorld__LeaveLevel_800680E4(gWorld, -1, 0);
        break;
    case kContinueCardFull:
        lbl_80404E84 = 1;
        gWorld->hud->CloseMessage();
        gGame->setup.unk_24 = 2;
        CWorld__LeaveLevel_800680E4(gWorld, -1, 0);
        break;
    case kConfirmOverwrite: menu->ConfirmOverwrite(); break;
    case kRefuseOverwrite: menu->RefuseOverwrite(); break;
    case kConfirmNewSave: menu->ConfirmNewSave(); break;
    case kResult216: menu->MemoryCardMenu_v136(); break;
    case kResult217: menu->MemoryCardMenu_v137(); break;
    case kAskDeleteFile: menu->MemoryCardMenu_v130(); break;
    case kConfirmDelete: menu->ConfirmDelete(); break;
    case kRefuseDelete: menu->RefuseDelete(); break;
    case kCancelMenuId:
        if (menu->confirmList.IsOpen()) menu->confirmList.Transition(0.0f, 0);
        menu->Leave();
        break;
    case kOk: menu->MemoryCardMenu_v124(); break;
    case kRetry: menu->Retry(); break;
    case kAskFormat: menu->MemoryCardMenu_v126(); break;
    case kConfirmFormat: menu->ConfirmFormat(); break;
    case kRefuseFormat: menu->RefuseFormat(); break;
    case kHardReset: menu->HardReset(); break;
    case kShowGames: menu->ShowGames(); break;
    }
    if (menu->games.IsOpen()) {
        switch (result) {
        case kCancelMenuId:
            menu->Leave();
            break;
        case kGame1:
        case kGame2:
        case kGame3:
            menu->StartGameAction();
            break;
        case kNewGame:
            menu->PickNewGame();
            break;
        }
    }
}

// The task of StartAction: runs the action of the screen that owns it.
extern "C" void MemoryCardMenu__RunTask() {
    for (MemoryCardMenu* menu = lbl_80404E9C; menu; menu = menu->nextMenu) {
        if (menu->task == lbl_80405F20) {
            if (!menu->action) menu->action = &MemoryCardMenu::MemoryCardMenu_v142;
            (menu->*menu->action)();
        }
    }
    Task__Exit();
}

// Called when a task ends: its screen forgets it.
extern "C" void MemoryCardMenu__OnTaskExit(int task) {
    for (MemoryCardMenu* menu = lbl_80404E9C; menu; menu = menu->nextMenu)
        if (menu->task == (void*)task) menu->task = 0;
}
