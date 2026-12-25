// MenuList, a panel with a message and a scrolling list of entries: its entries, default look, buttons and style settings.
#include "game/functions.h"
#include "game/menu.h"

MenuListEntry::MenuListEntry(int id) {
    SetId(id);
    for (int i = 0; i < 2; i++) text.AddChild(&icons[i]);
}

// MenuListEntry::SetId. As a member it would put the vtable into this file.
extern "C" void MenuListEntry__SetId(MenuListEntry* self, int id) { self->id = id; }

int MenuListEntry::GetId() { return id; }

// The list starts closed and empty.
MenuList::MenuList() {
    wrapped = 0;
    selected = 0;
    previous = 0;
    callback = 0;
    unk_AAFC = 0;
    choice = kNoMenuId;
    isOpen = 0;
    entriesOffset = 0.0f;
    firstVisible = 0;
    lastVisible = 0;
    cancelId = kCancelMenuId;
    ShowHighlight(1);
    SetCenterSelected(0);
    frame.AddChild(&message);
    frame.AddChild(&unk_A8C4);
    frame.AddChild(&scrollBar);
    frame.AddChild(&hints);
    Open(0.0f, 0);
    Transition(0.0f, 0);
}

MenuList::~MenuList() { ClearItems(); }

void MenuList::LoadTextures(const char* name) {
    ReleaseTextures();
    textures = (void*)dblLoad(name, 0, 0);
}

// Forgets the texture database without freeing it.
void MenuList::ReleaseTextures() { textures = 0; }

void* MenuList::GetTextures() { return textures; }

// Empties the list and sets the default look: 320 * 256 pixels in the middle of the parent or the screen, blue frame,
// yellow title, orange entries, the selected one white.
void MenuList::Reset() {
    MenuPanel::Reset();
    ClearItems();
    SetSize(320.0f, 256.0f);
    SetPivot(0.5f, 0.5f);
    if (!parent) SetScreenPos(0.5f, 0.5f);
    else SetPos(parent->props.width * 0.5f, parent->props.height * 0.5f);
    SetColor(0.0f, 0.0f, 0.7f, 0.4f);
    backFrame.SetColor(1.0f, 1.0f, 0.6f, 1.0f);
    SetTitleColor(1.0f, 1.0f, 0.6f, 1.0f);
    SetTitleStyle(75.0f, 0.0f, 0.5f);
    SetTitleShadow(1, 0xFF, 2, 2);
    SetEntryColor(1.0f, 0.75f, 0.3f, 1.0f);
    SetSelectedColor(1.0f, 1.0f, 1.0f, 1.0f);
    SetSelectedScale(1.0f, 1.0f);
    SetEntryShadow(1, 0xFF, 2, 2);
    SetEntryStyle(28.0f, -4.0f, 0.0f);
    SetEntryPivot(0.5f);
    SetMinVisible(2);
    SetMargins(0.0f, 0.0f, 0.0f, 0.0f);
    SelectFirst();
    SetColumnCount(1);
    SetEntryGap(0.0f);
}

// Adds an entry at the end of the list.
void MenuList::AddItem(const char* text, int id) {
    MenuListEntry* entry = new MenuListEntry(id);
    if (entry) {
        entry->text.EnsureAnimSet(0);
        entry->text.SetText(text);
        entry->text.SetPivot(0.5f, 0.5f);
        frame.AddChild(&entry->text);
        if (entry == selected) entry->text.SetColor(selectedColor.r, selectedColor.g, selectedColor.b, selectedColor.a);
        else entry->text.SetColor(entryColor.r, entryColor.g, entryColor.b, entryColor.a);
    }
    entries.AddChild(entry);
}

// Has no effect on the list: it makes a new entry with this id, finds it at once and deletes it again.
void MenuList::RemoveItem(int id) {
    for (MenuListEntry* entry = new MenuListEntry(id); entry; entry = (MenuListEntry*)entry->GetNext()) {
        if (entry->GetId() == id) {
            delete entry;
            break;
        }
    }
}

// Deletes all entries and the title.
void MenuList::ClearItems() {
    SetTitle("");
    highlight.RemoveFromParent();
    unk_A8C4.RemoveFromParent();
    while (entries.GetFirstChild()) delete entries.GetFirstChild();
    selected = 0;
    previous = 0;
}

void MenuList::SetCancelId(int id) { cancelId = id; }

void MenuList::OnUp() { SelectPrev(); }

void MenuList::OnDown() { SelectNext(); }

void MenuList::OnLeft() {}

void MenuList::OnRight() {}

void MenuList::OnSelect() {
    if (selected) Choose(selected->GetId());
}

// The callback gets the second argument of SetCallback, not callbackArg.
void MenuList::OnCancel() {
    if (callback) callback(cancelId, (void*)unk_AAFC);
}

void MenuList::MenuList_v123() {
    if (callback) callback(cancelId, (void*)unk_AAFC);
}

// Colour of the entries that are not selected; UpdateSprites applies it.
void MenuList::SetEntryColor(float r, float g, float b, float a) {
    entryColor.r = r;
    entryColor.g = g;
    entryColor.b = b;
    entryColor.a = a;
}

// Also recolours the selected entry and draws the list.
void MenuList::SetSelectedColor(float r, float g, float b, float a) {
    selectedColor.r = r;
    selectedColor.g = g;
    selectedColor.b = b;
    selectedColor.a = a;
    for (MenuListEntry* entry = (MenuListEntry*)entries.GetFirstChild(); entry; entry = (MenuListEntry*)entry->GetNext()) {
        if (entry == selected) entry->text.SetColor(selectedColor.r, selectedColor.g, selectedColor.b, selectedColor.a);
    }
    SelectionChanged();
    Draw();
}

void MenuList::SetSelectedScale(float x, float y) {
    selectedScale.x = x;
    selectedScale.y = y;
}

void MenuList::SetEntryShadow(int on, int alpha, int x, int y) {
    entryShadow = on;
    entryShadowAlpha = alpha;
    entryShadowX = x;
    entryShadowY = y;
}

void MenuList::SetEntryStyle(float height, float spacing, float wrapWidth) {
    entryHeight = height;
    entrySpacing = spacing;
    entryWrapWidth = wrapWidth;
}

void MenuList::SetEntryPivot(float x) { entryPivot = x; }

void MenuList::SetMinVisible(int n) { minVisible = n; }
