// The list of saved games, and the construction, card messages and format dialog of the memory card screens.
#define OWNS_8004159C
#include "game/functions.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80404E94;            // the card was just formatted: the menus cannot be left
}

// Images in shell\gadgets.dbl.
enum GadgetImage {
    kGadgetPanel = 9,
    kGadgetStick = 0x12,            // pad controls
    kGadgetDelete = 0x16,
    kGadgetSelect = 0x17,
    kGadgetBack = 0x18
};

// Results of the memory card screens.
enum CardMenuResult {
    kConfirmFormat = 0x203,
    kRefuseFormat = 0x204,
    kGame1 = 0x210,
    kGame2 = 0x211,
    kGame3 = 0x212,
    kNewGame = 0x213
};

PickGameMenu::PickGameMenu() {
    frame.AddChild(&title);
    frame.AddChild(&games);
    frame.AddChild(&description);
    description.frame.AddChild(&descriptionHints);
}

// PickGameMenu::Setup. As a member it would put the vtable and a copy of the destructor into this file.
extern "C" void PickGameMenu__Setup(PickGameMenu* menu, int withNewGame) {
    menu->LoadTextures("shell\\gadgets.dbl");
    menu->Init(menu->GetTextures(), kGadgetPanel, 0, 1, 1);
    menu->SetTitleStyle(56.0f, -4.0f, 0.5f);
    menu->SetTitleShadow(1, 0xFF, 2, 2);
    menu->SetSize(GetScreenWidthF() * 0.7f, GetScreenHeightF() * 0.62f);
    menu->Open(0.75f, 0);
    menu->SetIdleAnimation(1);
    menu->SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    menu->SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    menu->backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    menu->SetMargins(0.0f, 0.0f, 0.0f, 40.0f);
    menu->SetLayer(0x6000);
    menu->hints.SetHint(0, "Move", menu->GetTextures(), kGadgetStick);
    menu->hints.SetHint(1, "Select", menu->GetTextures(), kGadgetSelect);
    if (lbl_80404E94 == 0) menu->hints.SetHint(2, "Back", menu->GetTextures(), kGadgetBack);
    menu->hints.SetHint(3, "Delete", menu->GetTextures(), kGadgetDelete);
    menu->hints.SetScale(1.0f, 1.25f);
    menu->hints.SetLabelStyles(28.0f, -4.0f, 0.0f);

    menu->games.Reset();
    menu->games.SetMargins(16.0f, 16.0f, 16.0f, 16.0f);
    menu->games.SetPos(menu->props.width * 0.2f, menu->props.height * 0.58f);
    menu->games.SetSize(menu->props.width * 0.3f, menu->props.height * 0.7f);
    menu->games.SetEntryStyle(32.0f, -4.0f, 0.0f);
    menu->games.SetEntryShadow(0, 0xFF, 2, 2);
    menu->games.SetSelectedScale(1.0f, 1.0f);
    menu->games.SetEntryColor(0.87f, 0.66f, 0.24f, 1.0f);
    menu->games.SetSelectedColor(0.91f, 0.79f, 0.55f, 1.0f);
    menu->games.SetTitle("Pick a Game");
    menu->games.SetTitleStyle(40.0f, -4.0f, 0.5f);
    menu->games.SetTitleShadow(1, 0xFF, 2, 2);
    menu->games.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    if (withNewGame) menu->games.AddItem("New Game", kNewGame);
    menu->games.AddItem("Game 1", kGame1);
    menu->games.AddItem("Game 2", kGame2);
    menu->games.AddItem("Game 3", kGame3);
    menu->games.SelectItem(kGame1);
    menu->games.Open(0.0f, 0);

    menu->description.Reset();
    menu->description.SetMargins(16.0f, 16.0f, 16.0f, 16.0f);
    menu->description.SetPos(menu->props.width * 0.65f, menu->props.height * 0.58f);
    menu->description.SetSize(menu->props.width * 0.6f, menu->props.height * 0.7f);
    menu->description.SetTitleStyle(40.0f, -4.0f, 0.5f);
    menu->description.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    menu->description.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    menu->description.SetMessageStyle(32.0f, -4.0f, 0.5f);
    menu->description.SetMessageShadow(1, 0xFF, 2, 2);
    menu->description.Open(0.0f, 0);
    menu->description.message.SetWrapWidth(menu->props.width * 0.6f);
    Sfx__Play2D("menu_fade2", 1.0f, 0, 0.0f);
}

// Appends the menu to the list of all memory card menus.
MemoryCardMenu::MemoryCardMenu() {
    action = &MemoryCardMenu::MemoryCardMenu_v142;
    task = 0;
    nextMenu = 0;
    textures = 0;
    if (!lbl_80404E9C) {
        lbl_80404E9C = this;
    } else {
        MemoryCardMenu* last = lbl_80404E9C;
        while (last->nextMenu) last = last->nextMenu;
        last->nextMenu = this;
    }
    AddChild(&accessPanel);
    AddChild(&statusPanel);
    AddChild(&text);
    AddChild(&errorList);
    AddChild(&games);
    AddChild(&confirmList);
}

MemoryCardMenu::~MemoryCardMenu() {
    if (task) Task__Kill(task);
    task = 0;
    if (lbl_80404E9C == this) {
        lbl_80404E9C = nextMenu;
    } else {
        for (MemoryCardMenu* menu = lbl_80404E9C; menu && menu->nextMenu; menu = menu->nextMenu)
            if (menu->nextMenu == this) menu->nextMenu = nextMenu;
    }
    ReleaseTextures();
}

void MemoryCardMenu::Setup() {
    LoadTextures("shell\\gadgets.dbl");
    SetSize(GetScreenWidthF(), GetScreenHeightF());
    SetPivot(0.5f, 0.5f);
    SetScreenPos(0.5f, 0.5f);
    cardStatus = gMemoryCard->IsEmpty();
    cardFormatted = 0;
}

void MemoryCardMenu::StartFirstAction() { StartAction(&MemoryCardMenu::MemoryCardMenu_v142); }

void MemoryCardMenu::AskFormat() {
    void* gadgets = (void*)dblLoad("shell\\gadgets.dbl", 0, 0);
    confirmList.Init(gadgets, kGadgetPanel, 0, 1, 1);
    confirmList.AddSize(80.0f, 48.0f);
    confirmList.SetMessage("Formatting the Memory Card in Slot A will erase all previously saved data. "
                           "Do you wish to proceed with formatting?");
    confirmList.message.SetWrapWidth(GetScreenWidthF() * 0.6f);
    confirmList.SetMessageStyle(32.0f, -4.0f, 0.5f);
    confirmList.SetMessageShadow(1, 0xFF, 2, 2);
    confirmList.ShowHighlight(1);
    confirmList.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    confirmList.SetTitle("Attention");
    confirmList.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    confirmList.SetTitleStyle(48.0f, -4.0f, 0.5f);
    confirmList.SetTitleShadow(1, 0xFF, 2, 2);
    confirmList.SetEntryStyle(42.0f, -4.0f, 0.0f);
    confirmList.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    confirmList.AddItem("Yes", kConfirmFormat);
    confirmList.AddItem("No", kRefuseFormat);
    confirmList.SelectItem(kRefuseFormat);
    confirmList.Open(0.75f, 0);
    confirmList.SetIdleAnimation(1);
    confirmList.SetCancelId(kRefuseFormat);
    confirmList.SetCallback(MemoryCardMenu__OnResult, (int)this);
    confirmList.SetMargins(8.0f, 8.0f, 0.0f, 48.0f);
    confirmList.SetLayer(0x5000);
    confirmList.hints.SetHint(0, "Move", gadgets, kGadgetStick);
    confirmList.hints.SetHint(1, "Select", gadgets, kGadgetSelect);
    confirmList.hints.SetLabelStyles(32.0f, -4.0f, 0.0f);
}

void MemoryCardMenu::StartFormat() { StartAction(&MemoryCardMenu::FormatCard); }

void MemoryCardMenu::LoadTextures(const char* name) {
    ReleaseTextures();
    textures = (void*)dblLoad(name, 0, 0);
}

void MemoryCardMenu::ReleaseTextures() { textures = 0; }

void* MemoryCardMenu::GetTextures() { return textures; }

void MemoryCardMenu::MemoryCardMenu_v109() {}

// Opens the message about the state of the card in place of the two panels.
void MemoryCardMenu::ShowCardStatus(int status) {
    cardStatus = status;
    accessPanel.Transition(0.2f, 0);
    statusPanel.Transition(0.2f, 0);
    errorList.Init(GetTextures(), kGadgetPanel, 0, 1, 1);
    float width = GetScreenWidthF() * 0.7f;
    errorList.SetSize(width, GetScreenHeightF() * 0.63f);
    errorList.message.SetWrapWidth(GetScreenWidthF() * 0.64f);
    errorList.SetTitleStyle(56.0f, -4.0f, 0.5f);
    errorList.SetTitleShadow(1, 0xFF, 2, 2);
    errorList.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    errorList.SetMessageColor(0.8f, 1.0f, 0.8f, 1.0f);
    errorList.SetMessageStyle(28.0f, -4.0f, 0.5f);
    errorList.SetMessageShadow(1, 0xFF, 2, 2);
    errorList.SetCallback(MemoryCardMenu__OnResult, (int)this);
    errorList.SetMinVisible(3);
    errorList.SetLayer(0x5000);
    errorList.SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    errorList.SetMargins(0.0f, 0.0f, 0.0f, 48.0f);
    errorList.hints.SetHint(0, "Move", GetTextures(), kGadgetStick);
    errorList.hints.SetHint(1, "Select", GetTextures(), kGadgetSelect);
    if (gWorld) errorList.hints.SetHint(2, "Cancel", GetTextures(), kGadgetBack);
    errorList.hints.SetLabelStyles(32.0f, -4.0f, 0.0f);
    errorList.hints.SetStacked(1);
    errorList.hints.SetHintOffset(0, 0.0f, 8.0f);
    errorList.hints.SetHintOffset(1, 145.0f, 8.0f);
    errorList.hints.SetHintOffset(2, 280.0f, 8.0f);
    errorList.ClearItems();
    SetupCardStatus(status);
    errorList.Open(0.75f, 0);
    errorList.SetIdleAnimation(1);
}

void MemoryCardMenu::MemoryCardMenu_v111() { ShowCardStatus(6); }
