// Message boxes of the memory card screens, the "Delete File" dialog and what the entries of their lists do.
#define OWNS_80044770
#include "game/functions.h"
#include "game/engine.h"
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
    kRefuseFormat = 0x204,
    kConfirmDelete = 0x206,
    kGame1 = 0x210
};

void MemoryCardMenu::MemoryCardMenu_v112(int status) { ShowCardStatus(status); }

void MemoryCardMenu::ShowAccessing() {
    statusPanel.Transition(0.2f, 0);
    accessPanel.Init(GetTextures(), kGadgetPanel, 0, 1, 1);
    float width = GetScreenWidthF() * 0.5f;
    accessPanel.SetSize(width, GetScreenWidthF() * 0.45f);
    accessPanel.SetMessageStyle(30.0f, -4.0f);
    accessPanel.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    accessPanel.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    accessPanel.SetMessageShadow(1, 0xFF, 2, 2);
    accessPanel.SetTitleStyle(64.0f, -4.0f, 0.5f);
    accessPanel.SetTitleShadow(1, 0xFF, 2, 2);
    accessPanel.SetTitle("Accessing Data");
    accessPanel.SetMessage("Please wait...\nDo not remove the Memory Card in Slot A or press the POWER Button.");
    accessPanel.backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    accessPanel.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    accessPanel.message.SetOffset(0.0f, 20.0f);
    accessPanel.SetLayer(0x6000);
    accessPanel.Open(0.75f, 0);
}

void MemoryCardMenu::ShowStatus(const char* title, const char* text) {
    accessPanel.Transition(0.2f, 0);
    statusPanel.Init(GetTextures(), kGadgetPanel, 0, 1, 1);
    float width = GetScreenWidthF() * 0.5f;
    statusPanel.SetSize(width, GetScreenWidthF() * 0.45f);
    statusPanel.SetMessageShadow(1, 0xFF, 2, 2);
    statusPanel.SetTitleStyle(56.0f, -4.0f, 0.5f);
    statusPanel.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    statusPanel.SetTitleShadow(1, 0xFF, 2, 2);
    statusPanel.SetTitle(title);
    statusPanel.backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    statusPanel.SetMessage(text);
    statusPanel.SetMessageStyle(30.0f, -4.0f);
    statusPanel.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    float widthAgain = GetScreenWidthF() * 0.5f;
    statusPanel.SetSize(widthAgain, GetScreenWidthF() * 0.45f);
    statusPanel.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    statusPanel.message.SetOffset(0.0f, 20.0f);
    statusPanel.SetLayer(0x6000);
    statusPanel.Open(0.75f, 0);
}

// Reads the save file from the card.
void MemoryCardMenu::MemoryCardMenu_v119() { SaveGame__ReadDataFromCard((char*)gGame->saveGame); }

void MemoryCardMenu::SetSaveSlot(int i) { gGame->saveGame->slot = i; }

int MemoryCardMenu::GetSaveSlot() { return gGame->saveGame->slot; }

void MemoryCardMenu::MemoryCardMenu_v118() { MemoryCardMenu_v140(); }

// Marks the current slot as valid and writes the save file to the card.
void MemoryCardMenu::ClearSaveSlot() {
    SaveGame* save = gGame->saveGame;
    save->slotErrors[GetSaveSlot()] = 0;
    SaveGame__WriteToCard(gGame->saveGame);
}

// In a level the pause menu opens again.
void MemoryCardMenu::Leave() {
    if (lbl_80404E94) return;
    games.Transition(0.2f, 0);
    StreamQueue__FadeOut(&gSound->dialog, 0.0f);
    StreamQueue__Kill(&gSound->dialog);
    StopTask();
    CWorld* world = gWorld;
    if (world->setup->state == SETUP_LEVEL) world->hud->OpenPauseList();
}

// Goes on without the card: back to the pause menu, or from the title or main menu into the game.
void MemoryCardMenu::MemoryCardMenu_v124() {
    switch (gWorld->setup->state) {
    case SETUP_LEVEL:
        gWorld->hud->OpenPauseList();
        break;
    case SETUP_TITLE:
    case SETUP_MAIN_MENU:
        CWorld__NewGame(gWorld, 1);
        break;
    }
}

void MemoryCardMenu::Retry() {
    if (games.IsOpen()) games.Transition(0.2f, 0);
    StartFirstAction();
}

void MemoryCardMenu::MemoryCardMenu_v126() { AskFormat(); }

void MemoryCardMenu::ConfirmFormat() {
    confirmList.Transition(0.2f, 0);
    StartFormat();
}

void MemoryCardMenu::RefuseFormat() {
    confirmList.Transition(0.2f, 0);
    StartFirstAction();
}

// "Yes" deletes the whole save file, not only the game that the message names.
// "No" has the id of the format dialog, so it ends in RefuseFormat.
void MemoryCardMenu::AskDelete() {
    void* gadgets = (void*)dblLoad("shell\\gadgets.dbl", 0, 0);
    confirmList.Init(gadgets, kGadgetPanel, 0, 1, 1);
    confirmList.AddSize(80.0f, 48.0f);
    confirmList.SetTitle("Delete File");
    confirmList.ShowHighlight(1);
    confirmList.SetMessage(CMenuItem__Printf("Do you really want to delete Game %d?", gGame->saveGame->slot + 1));
    confirmList.message.SetWrapWidth(GetScreenWidthF() * 0.6f);
    confirmList.SetMessageStyle(32.0f, -4.0f, 0.5f);
    confirmList.SetMessageShadow(1, 0xFF, 2, 2);
    confirmList.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    confirmList.SetTitle("Attention");
    confirmList.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    confirmList.SetTitleStyle(48.0f, -4.0f, 0.5f);
    confirmList.SetTitleShadow(1, 0xFF, 2, 2);
    confirmList.SetEntryStyle(42.0f, -4.0f, 0.0f);
    confirmList.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    confirmList.AddItem("Yes", kConfirmDelete);
    confirmList.AddItem("No", kRefuseFormat);
    confirmList.SelectItem(kRefuseFormat);
    confirmList.Open(0.75f, 0);
    confirmList.SetIdleAnimation(1);
    confirmList.SetCancelId(kRefuseFormat);
    confirmList.SetCallback(MemoryCardMenu__OnResult, (int)this);
    confirmList.SetMargins(8.0f, 8.0f, 0.0f, 48.0f);
    confirmList.SetLayer(0xF000);
    confirmList.hints.SetHint(0, "Move", gadgets, kGadgetStick);
    confirmList.hints.SetHint(1, "Select", gadgets, kGadgetSelect);
    confirmList.hints.SetHint(2, "Cancel", gadgets, kGadgetBack);
    confirmList.hints.SetLabelStyles(32.0f, -4.0f, 0.0f);
}

void MemoryCardMenu::MemoryCardMenu_v130() { AskDelete(); }

// Asks the system thread for a hot reset into the menu of the console ("Manage Memory Card") and waits for it.
void MemoryCardMenu::HardReset() {
    CEngine* engine = gEngine;
    S32 message[3];                 // arguments of OSResetSystem: kind, code, force the menu
    message[0] = 1;
    message[1] = 0;
    message[2] = 1;
    EngineBase__RequestReset(engine, message);
    for (;;)
        ;
}

// The slot of the picked game counts as invalid until the new save is written.
void MemoryCardMenu::ConfirmOverwrite() {
    SaveGame* save = gGame->saveGame;
    SaveGame__SetSlotError(save, (char*)(games.games.GetSelectedId() - kGame1), 1);
    confirmList.Transition(0.2f, 0);
    StartAction(&MemoryCardMenu::MemoryCardMenu_v147);
}

void MemoryCardMenu::RefuseOverwrite() {
    confirmList.Transition(0.2f, 0);
    games.Open(0.75f, 0);
}

static inline void MarkSlotInvalid(SaveGame* save) { save->slotErrors[save->slot] = 1; }

void MemoryCardMenu::ConfirmNewSave() {
    MarkSlotInvalid(gGame->saveGame);
    confirmList.Transition(0.2f, 0);
    StartAction(&MemoryCardMenu::MemoryCardMenu_v147);
}

void MemoryCardMenu::ShowGames() {
    confirmList.Transition(0.0f, 0);
    PickGameMenu__Setup(&games, 0, 1);
    games.SetTitle("Load Game");
    games.games.SetCallback(MemoryCardMenu__OnResult, (int)this);
    MemoryCardMenu_v140();
}

// Goes back to the pause menu.
void MemoryCardMenu::MemoryCardMenu_v136() {
    confirmList.Transition(0.2f, 0);
    StreamQueue__FadeOut(&gSound->dialog, 0.0f);
    StreamQueue__Kill(&gSound->dialog);
    gWorld->hud->OpenPauseList();
}

// Same as slot 136.
void MemoryCardMenu::MemoryCardMenu_v137() {
    confirmList.Transition(0.2f, 0);
    StreamQueue__FadeOut(&gSound->dialog, 0.0f);
    StreamQueue__Kill(&gSound->dialog);
    gWorld->hud->OpenPauseList();
}

void MemoryCardMenu::ConfirmDelete() {
    confirmList.Transition(0.2f, 0);
    StartAction(&MemoryCardMenu::DeleteGameFile);
}

void MemoryCardMenu::RefuseDelete() {
    confirmList.Transition(0.2f, 0);
    games.Open(0.75f, 0);
}

void MemoryCardMenu::StartGameAction() { StartAction(&MemoryCardMenu::MemoryCardMenu_v144); }
