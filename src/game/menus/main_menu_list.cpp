// The list of entries of a main menu screen: building and emptying it, and the default reaction to the buttons.
#include "game/functions.h"
#include "game/menu.h"

MainMenuItem::MainMenuItem(int id) : id(id) {
    place.AddChild(&body);
    body.AddChild(&icon);
    icon.AddChild(&label);
    AddChild(&glow);
    AddChild(&place);
}

MainMenuItem* MainMenuItem::GetNextItem() { return (MainMenuItem*)next; }

MainMenuItem* MainMenuItem::GetPrevItem() { return (MainMenuItem*)prev; }

MainMenuList::MainMenuList() {
    selected = 0;
    previous = 0;
    SetHasLayout(0);
}

MainMenuList::~MainMenuList() { Shutdown(); }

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

void MainMenuList::Shutdown() { DeleteItems(); }

void MainMenuList::OnUp() { SelectPrev(); }

void MainMenuList::OnDown() { SelectNext(); }

void MainMenuList::OnLeft() {}

void MainMenuList::OnRight() {}

void MainMenuList::OnSelect() {}

void MainMenuList::OnCancel() {}
