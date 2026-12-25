// The list of entries of the main menu, and the menu without its contents: input, cheat codes, fades.
#define OWNS_8003D960
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

// Buttons of the cheat codes, as bits of the recorded input.
enum CheatButton {
    kCheatY = 1,
    kCheatB = 2,
    kCheatX = 4,
    kCheatL = 8,
    kCheatR = 0x10
};

enum { kCheatLength = 8 };

extern "C" {
extern S32 lbl_80405C38;                    // an entry was chosen and waits for the delay
extern S32 lbl_80404E8C;                    // number of recorded inputs
extern S32 lbl_8039115C[kCheatLength];      // the last inputs, a ring
extern S32 lbl_803910FC[kCheatLength];      // Y L X B R X Y L: the extras
extern S32 lbl_8039111C[kCheatLength];      // L R X Y R B B X: the Dinky Games
extern S32 lbl_8039113C[kCheatLength];      // B X Y L L X R B: the characters

void MainMenuBase__RefreshTexture(MainMenuBase* self);
}

// Selects the entry below, the first if none is selected. The last one stays selected.
void MainMenuList::SelectNext() {
    previous = selected;
    if (!selected) {
        selected = (MainMenuItem*)firstChild;
    } else {
        selected = (MainMenuItem*)selected->next;
        if (!selected) SelectLast();
        else if (gRequestedLevel[0] == LEVEL_INTRO) Sfx__Play2D("menu_down", 1.0f, 0, 2.0f);
    }
}

// Selects the entry above, the first if none is selected. The first one stays selected.
void MainMenuList::SelectPrev() {
    previous = selected;
    if (!selected) {
        selected = (MainMenuItem*)firstChild;
    } else {
        selected = (MainMenuItem*)selected->prev;
        if (!selected) SelectFirst();
        else if (gRequestedLevel[0] == LEVEL_INTRO) Sfx__Play2D("menu_up", 1.0f, 0, 2.0f);
    }
}

void MainMenuList::MarkUnchanged() { previous = selected; }

void MainMenuList::SelectFirst() { selected = (MainMenuItem*)firstChild; }

void MainMenuList::SelectLast() {
    if (!selected) {
        SelectFirst();
        if (!selected) return;
    }
    while (selected->next) selected = (MainMenuItem*)selected->next;
}

void MainMenuList::SetHasLayout(int on) { hasLayout = on; }

// Selects the first entry if there is no selection yet.
MainMenuItem* MainMenuList::GetSelected() {
    if (!selected) selected = (MainMenuItem*)firstChild;
    return selected;
}

MainMenuItem* MainMenuList::GetPrevious() { return previous; }

int MainMenuList::GetSelectedId() {
    MainMenuItem* item = selected;
    int id;
    if (!item) id = 0;
    else id = item->GetId();
    return id;
}

// 0 also if the item is not in the list.
int MainMenuList::GetItemIndex(MainMenuItem* item) {
    int i = 0;
    for (MainMenuItem* it = (MainMenuItem*)firstChild; it; it = it->GetNextItem()) {
        if (it == item) return i;
        i++;
    }
    return 0;
}

// Null past the end.
MainMenuItem* MainMenuList::GetItem(int i) {
    MainMenuItem* item = (MainMenuItem*)firstChild;
    for (int n = 0; n < i; n++)
        if (item) item = item->GetNextItem();
    return item;
}

void MainMenuList::UpdateSprites() {
    MenuItem::UpdateSprites();
    if (hasLayout) Layout();
}

void MainMenuList::Layout() {}

MainMenuBase::MainMenuBase() {
    inputDelay = 0;
    playerCount = 1;
}

void MainMenuBase::DeleteItems() { list.DeleteItems(); }

void MainMenuBase::AddItem(const char* label, int id) { list.AddItem(label, id); }

// Compares the last inputs with a cheat code. An input matches if it has the button of the code among others.
#define CHECK_CHEAT(code, unlock)                                                                                  \
    for (j = 0; j < kCheatLength && (code[j] & lbl_8039115C[(j + lbl_80404E8C) % kCheatLength]); j++) {            \
        if (j == kCheatLength - 1) {                                                                               \
            Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);                                                               \
            unlock = 1;                                                                                            \
        }                                                                                                          \
    }

// Reads the pads of the players. While a chosen entry waits, it is selected again on every update,
// which counts its delay down.
void MainMenuBase::PollInput() {
    if (inputDelay > 0) {
        inputDelay--;
        return;
    }
    if (lbl_80405C38 == 0) {
        if (gWorld->hud->unk_8AE00 != -1) return;
        for (int i = 0; i < playerCount; i++) {
            if (!gInput->HasDevice(i)) continue;
            player = i;
            InputDevice* pad = gInput->GetPlayerDevice(i);
            if (!pad) continue;
            int buttons = 0;
            if (gGame->menuScreen == 0) {
                if (pad->IsPressed(PADKEY_Y)) buttons |= kCheatY;
                if (pad->IsPressed(PADKEY_B)) buttons |= kCheatB;
                if (pad->IsPressed(PADKEY_X)) buttons |= kCheatX;
                if (pad->IsPressed(PADKEY_L)) buttons |= kCheatL;
                if (pad->IsPressed(PADKEY_R)) buttons |= kCheatR;
                if (buttons) {
                    int j;
                    lbl_8039115C[lbl_80404E8C % kCheatLength] = buttons;
                    lbl_80404E8C++;
                    CHECK_CHEAT(lbl_803910FC, gGame->unlockExtras)
                    CHECK_CHEAT(lbl_8039111C, gGame->unlockDinkyGames)
                    CHECK_CHEAT(lbl_8039113C, gGame->unlockCharacters)
                }
            }
            if (MenuInput__UpPressed(i)) OnStickUp();
            if (MenuInput__DownPressed(i)) OnStickDown();
            if (MenuInput__LeftPressed(i)) OnStickLeft();
            if (MenuInput__RightPressed(i)) OnStickRight();
            if (pad->IsPressed(PADKEY_Y)) DebugTextPager_v15();
            if (pad->IsPressed(PADKEY_A)) DebugTextPager_v18();
            if (pad->IsPressed(PADKEY_B)) DebugTextPager_v17();
            if (pad->IsPressed(PADKEY_X)) DebugTextPager_v16();
            if (pad->IsPressed(PADKEY_START)) DebugTextPager_v19();
            if (pad->IsPressed(14)) DebugTextPager_v20();
        }
    } else {
        DebugTextPager_v18();
    }
}

// Tells the menu which entry lost the selection and which one has it now.
void MainMenuBase::SelectionChanged() {
    if (list.GetSelected() == list.GetPrevious()) return;
    if (list.GetPrevious()) {
        OnItemDeselected();
        MainMenuBase_v36();
    }
    if (list.GetSelected()) OnItemSelected();
}

// MainMenuBase::RefreshTexture
extern "C" void MainMenuBase__RefreshTexture(MainMenuBase* self) {
    self->DebugTextPager::RefreshTexture();
    self->list.Draw();
    self->hints.Draw();
}

void MainMenuBase::OnUp() {
    list.OnUp();
    SelectionChanged();
}

void MainMenuBase::OnDown() {
    list.OnDown();
    SelectionChanged();
}

void MainMenuBase::OnSelect() { list.OnSelect(); }

void MainMenuBase::OnCancel() { list.OnCancel(); }

void MainMenuBase::OnRight() {
    list.OnRight();
    SelectionChanged();
}

void MainMenuBase::OnLeft() {
    list.OnLeft();
    SelectionChanged();
}

void MainMenuBase::OnItemSelected() {}

// The icon goes back to its normal scale within a tenth of a second.
void MainMenuBase::OnItemDeselected() {
    MainMenuItem* item = list.GetPrevious();
    if (!item) return;
    if (!item->icon.anims) item->icon.EnsureAnimSet(0);
    item->icon.anims->scale.x.ClearKeys();
    item->icon.anims->scale.x.SetKey(0.0f, item->icon.props.scale.x);
    item->icon.anims->scale.x.SetKey(0.1f, 1.0f);
    item->icon.anims->scale.x.SetSmooth(1);
    item->icon.anims->scale.x.Restart(0);
    item->icon.anims->scale.y.ClearKeys();
    item->icon.anims->scale.y.SetKey(0.0f, item->icon.props.scale.y);
    item->icon.anims->scale.y.SetKey(0.1f, 1.0f);
    item->icon.anims->scale.y.SetSmooth(1);
    item->icon.anims->scale.y.Restart(0);
}

void MainMenuBase::MainMenuBase_v36() {}

// On the first screen the entries fade in one after the other, 0.2 seconds apart. On the others their glow fades in,
// for each entry 0.2 seconds slower than for the one before.
void MainMenuBase::OnShow() {
    int count = list.CountChildren();
    MainMenuItem* item = list.GetItem(0);
    for (int i = 0; i < count; i++) {
        item->unk_85C.Reset();
        if (!item->unk_6C0.anims) item->unk_6C0.EnsureAnimSet(0);
        if (!gGame->menuScreen) {
            item->unk_6C0.anims->treeColor.a.ClearKeys();
            item->unk_6C0.anims->treeColor.a.SetSmooth(1);
            float start = i * 0.2f;
            item->unk_6C0.anims->treeColor.a.SetKey(start, 0.0f);
            item->unk_6C0.anims->treeColor.a.SetKey(start + 1.0f, 1.0f);
            item->unk_6C0.anims->treeColor.a.Restart(0);
        } else {
            item->glow.EnsureAnimSet(0);
            item->glow.anims->treeColor.a.ClearKeys();
            item->glow.anims->treeColor.a.SetKey(0.0f, 0.0f);
            item->glow.anims->treeColor.a.SetKey(i * 0.2f + 1.0f, 1.0f);
            item->glow.anims->treeColor.a.Restart(0);
        }
        item = item->GetNextItem();
    }
    hints.Show();
}

// All entries fade out within 0.2 seconds, the selected one also grows.
void MainMenuBase::OnHide() {
    int count = list.CountChildren();
    MainMenuItem* item = list.GetItem(0);
    for (int i = 0; i < count; i++) {
        if (!item->unk_85C.anims) item->unk_85C.EnsureAnimSet(0);
        if (item == list.GetSelected()) {
            item->unk_85C.anims->scale.x.SetKey(0.0f, 1.0f);
            item->unk_85C.anims->scale.x.SetKey(0.2f, 1.3f);
            item->unk_85C.anims->scale.x.SetEaseOut(1);
            item->unk_85C.anims->scale.x.Restart(0);
            item->unk_85C.anims->scale.y.SetKey(0.0f, 1.0f);
            item->unk_85C.anims->scale.y.SetKey(0.2f, 1.3f);
            item->unk_85C.anims->scale.y.SetEaseOut(1);
            item->unk_85C.anims->scale.y.Restart(0);
        }
        item->unk_85C.anims->treeColor.a.SetKey(0.0f, 1.0f);
        item->unk_85C.anims->treeColor.a.SetKey(0.2f, 0.0f);
        item->unk_85C.anims->treeColor.a.SetEaseOut(1);
        item->unk_85C.anims->treeColor.a.Restart(0);
        item->glow.EnsureAnimSet(0);
        item->glow.anims->treeColor.a.SetKey(0.0f, 1.0f);
        item->glow.anims->treeColor.a.SetKey(0.2f, 0.0f);
        item->glow.anims->treeColor.a.SetEaseOut(1);
        item->glow.anims->treeColor.a.Restart(0);
        item = item->GetNextItem();
    }
    hints.Hide();
}
