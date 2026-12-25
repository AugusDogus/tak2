// The list of entries of a main menu screen: building and emptying it, and the default reaction to the buttons.
#define OWNS_8003CD38
#include "game/functions.h"
#include "game/menu.h"

MainMenuItem::MainMenuItem(int id) : id(id) {
    unk_6C0.AddChild(&unk_85C);
    unk_85C.AddChild(&icon);
    icon.AddChild(&label);
    AddChild(&glow);
    AddChild(&unk_6C0);
}

// MainMenuItem::GetNextItem
extern "C" MainMenuItem* MainMenuItem__GetNextItem(MainMenuItem* self) { return (MainMenuItem*)self->next; }

// MainMenuItem::GetPrevItem
extern "C" MainMenuItem* MainMenuItem__GetPrevItem(MainMenuItem* self) { return (MainMenuItem*)self->prev; }

MainMenuList::MainMenuList() {
    selected = 0;
    previous = 0;
    SetHasLayout(0);
}

MainMenuList::~MainMenuList() { MainMenuList_v103(); }

// Adds an entry at the end and selects the first one.
void MainMenuList::AddItem(const char* label, int id) {
    MainMenuItem* item = new MainMenuItem(id);
    if (item) {
        AddChild(item);
        item->label.SetText(label);
    }
    SelectFirst();
}

void MainMenuList::DeleteItems() {
    while (firstChild) delete firstChild;
    selected = 0;
    previous = 0;
}

void MainMenuList::MainMenuList_v103() { DeleteItems(); }

void MainMenuList::OnUp() { SelectPrev(); }

void MainMenuList::OnDown() { SelectNext(); }

void MainMenuList::OnLeft() {}

void MainMenuList::OnRight() {}

void MainMenuList::OnSelect() {}

void MainMenuList::OnCancel() {}
