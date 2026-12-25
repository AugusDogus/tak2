// The list of saved games, and the construction, card messages and format dialog of the memory card screens.
#include "game/functions.h"
#include "game/menu.h"
#include "game/save.h"
#include "game/world.h"

extern "C" {
S32 gCardJustFormatted = 0;
S32 gMenuInputEnabled = 1;
MemoryCardMenu* gMemoryCardMenus = 0;
}

PickGameMenu::PickGameMenu() {
    frame.AddChild(&title);
    frame.AddChild(&games);
    frame.AddChild(&description);
    description.frame.AddChild(&descriptionHints);
}

// PickGameMenu::Setup. The last argument is not used. As a member it would put the vtable and a copy of the destructor into this file.
extern "C" void PickGameMenu__Setup(PickGameMenu* self, int withNewGame, int) {
    self->LoadTextures("shell\\gadgets.dbl");
    self->Init(self->GetTextures(), kGadgetPanel, 0, 1, 1);
    self->SetTitleStyle(56.0f, -4.0f, 0.5f);
    self->SetTitleShadow(1, 0xFF, 2, 2);
    self->SetSize(GetScreenWidthF() * 0.7f, GetScreenHeightF() * 0.62f);
    self->Open(0.75f, 0);
    self->SetIdleAnimation(1);
    self->SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    self->SetColor(0.0f, 0.0f, 0.0f, 0.0f);
    self->backFrame.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    self->SetMargins(0.0f, 0.0f, 0.0f, 40.0f);
    self->SetLayer(0x6000);
    self->hints.SetHint(0, "Move", self->GetTextures(), kGadgetStick);
    self->hints.SetHint(1, "Select", self->GetTextures(), kGadgetSelect);
    if (gCardJustFormatted == 0) self->hints.SetHint(2, "Back", self->GetTextures(), kGadgetBack);
    self->hints.SetHint(3, "Delete", self->GetTextures(), kGadgetY);
    self->hints.SetScale(1.0f, 1.25f);
    self->hints.SetLabelStyles(28.0f, -4.0f, 0.0f);

    self->games.Reset();
    self->games.SetMargins(16.0f, 16.0f, 16.0f, 16.0f);
    self->games.SetPos(self->props.width * 0.2f, self->props.height * 0.58f);
    self->games.SetSize(self->props.width * 0.3f, self->props.height * 0.7f);
    self->games.SetEntryStyle(32.0f, -4.0f, 0.0f);
    self->games.SetEntryShadow(0, 0xFF, 2, 2);
    self->games.SetSelectedScale(1.0f, 1.0f);
    self->games.SetEntryColor(0.87f, 0.66f, 0.24f, 1.0f);
    self->games.SetSelectedColor(0.91f, 0.79f, 0.55f, 1.0f);
    self->games.SetTitle("Pick a Game");
    self->games.SetTitleStyle(40.0f, -4.0f, 0.5f);
    self->games.SetTitleShadow(1, 0xFF, 2, 2);
    self->games.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    if (withNewGame) self->games.AddItem("New Game", kNewGame);
    self->games.AddItem("Game 1", kGame1);
    self->games.AddItem("Game 2", kGame2);
    self->games.AddItem("Game 3", kGame3);
    self->games.SelectItem(kGame1);
    self->games.Open(0.0f, 0);

    self->description.Reset();
    self->description.SetMargins(16.0f, 16.0f, 16.0f, 16.0f);
    self->description.SetPos(self->props.width * 0.65f, self->props.height * 0.58f);
    self->description.SetSize(self->props.width * 0.6f, self->props.height * 0.7f);
    self->description.SetTitleStyle(40.0f, -4.0f, 0.5f);
    self->description.SetTitleColor(0.82f, 0.48f, 0.14f, 1.0f);
    self->description.SetMessageColor(1.0f, 0.75f, 0.3f, 1.0f);
    self->description.SetMessageStyle(32.0f, -4.0f, 0.5f);
    self->description.SetMessageShadow(1, 0xFF, 2, 2);
    self->description.Open(0.0f, 0);
    self->description.message.SetWrapWidth(self->props.width * 0.6f);
    Sfx__Play2D("menu_fade2", 1.0f, 0, 0.0f);
}

// Appends the menu to the list of all memory card menus.
MemoryCardMenu::MemoryCardMenu() {
    action = &MemoryCardMenu::CheckCard;
    task = 0;
    nextMenu = 0;
    textures = 0;
    if (!gMemoryCardMenus) {
        gMemoryCardMenus = this;
    } else {
        MemoryCardMenu* last = gMemoryCardMenus;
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
    if (task) Task__Kill((Task*)task);
    task = 0;
    if (gMemoryCardMenus == this) {
        gMemoryCardMenus = nextMenu;
    } else {
        for (MemoryCardMenu* menu = gMemoryCardMenus; menu && menu->nextMenu; menu = menu->nextMenu)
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

void MemoryCardMenu::StartFirstAction() { StartAction(&MemoryCardMenu::CheckCard); }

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

void MemoryCardMenu::ShowFormatError() { ShowCardStatus(CARD_IO_ERROR); }
