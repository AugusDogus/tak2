// ItemSelector, a window with a row or column of entries: its animations and the moves of the selection.
#include "game/functions.h"
#include "game/menu.h"

void ItemSelector::OnCancel() {
    if (callback) CallFunctionWithArg(callback, kCancelMenuId);
}

void ItemSelector::SelectionChanged() {}

// Makes the frame rock by 5 degrees to both sides and pulse, over and over. Off removes all keys of its animators.
void ItemSelector::SetIdleAnimation(int on) {
    frame.EnsureAnimSet(0);
    if (on) {
        frame.anims->rotation.SetSmooth(1);
        frame.anims->rotation.SetKey(0.0f, -5.0f);
        frame.anims->rotation.AppendKey(2.0f, 5.0f);
        frame.anims->rotation.AppendKey(4.0f, -5.0f);
        frame.anims->rotation.Restart(1);
        frame.anims->scale.x.SetSmooth(1);
        frame.anims->scale.x.SetKey(0.0f, 1.0f);
        frame.anims->scale.x.AppendKey(1.0f, 1.1f);
        frame.anims->scale.x.AppendKey(1.0f, 1.0f);
        frame.anims->scale.x.Restart(1);
        frame.anims->scale.y.SetSmooth(1);
        frame.anims->scale.y.SetKey(0.0f, 1.0f);
        frame.anims->scale.y.AppendKey(0.6f, 1.0f);
        frame.anims->scale.y.AppendKey(1.0f, 1.1f);
        frame.anims->scale.y.AppendKey(1.0f, 1.0f);
        frame.anims->scale.y.SetLoopStart(0.6f);
        frame.anims->scale.y.Restart(1);
    } else {
        frame.anims->ClearAllKeys();
    }
}

// Mode 0: the window grows with a bounce in `time` seconds, fades in and turns by 180 degrees. Other modes: no animation.
void ItemSelector::Open(int mode, float time) {
    isOpen = 1;
    root.anims->ClearAllKeys();
    if (mode == 0) {
        root.anims->scale.y.SetSmooth(1);
        root.anims->scale.y.SetKey(0.0f, 0.0f);
        float t1 = time * 0.4f;
        root.anims->scale.y.SetKey(t1, 1.3f);
        float t2 = time * 0.6f;
        root.anims->scale.y.SetKey(t2, 0.9f);
        float narrow = 0.8f;
        float t3 = time * narrow;
        root.anims->scale.y.SetKey(t3, 1.05f);
        root.anims->scale.y.SetKey(time, 1.0f);
        root.anims->scale.y.Restart(0);
        root.anims->scale.x.SetSmooth(1);
        root.anims->scale.x.SetKey(0.0f, 0.0f);
        root.anims->scale.x.SetKey(t1, narrow);
        root.anims->scale.x.SetKey(t2, 1.1f);
        root.anims->scale.x.SetKey(t3, 0.95f);
        root.anims->scale.x.SetKey(time, 1.0f);
        root.anims->scale.x.Restart(0);
        root.anims->treeColor.a.SetKey(0.0f, 0.0f);
        root.anims->treeColor.a.SetKey(time * 0.2f, 1.0f);
        root.anims->treeColor.a.Restart(0);
        root.anims->rotation.SetSmooth(1);
        root.anims->rotation.SetKey(0.0f, 180.0f);
        root.anims->rotation.SetKey(time * 0.5f, 0.0f);
        root.anims->rotation.Restart(0);
    }
    OnOpen();
}

// Mode 0: the window shrinks to nothing in `time` seconds and fades out at the end. Other modes: no animation.
void ItemSelector::Close(int mode, float time) {
    isOpen = 0;
    root.anims->ClearAllKeys();
    if (mode == 0) {
        root.anims->scale.x.SetSmooth(1);
        root.anims->scale.x.SetKey(0.0f, 1.0f);
        root.anims->scale.x.SetKey(time, 0.0f);
        root.anims->scale.x.Restart(0);
        root.anims->scale.y.SetSmooth(1);
        root.anims->scale.y.SetKey(0.0f, 1.0f);
        root.anims->scale.y.SetKey(time, 0.0f);
        root.anims->scale.y.Restart(0);
        root.anims->treeColor.a.SetSmooth(1);
        root.anims->treeColor.a.SetKey(0.0f, 1.0f);
        root.anims->treeColor.a.SetKey(time * 0.7f, 1.0f);
        root.anims->treeColor.a.SetKey(time, 0.0f);
        root.anims->treeColor.a.Restart(0);
    }
    OnClose();
}

void ItemSelector::OnOpen() {}

void ItemSelector::OnClose() {}

int ItemSelector::GetSelectedId() { return selectedId; }

// Selects the enabled entry before the selected one. If all entries before it are disabled, the search goes on from the
// last one. The first entry must not be selected, and the search does not end if no entry is enabled.
void ItemSelector::SelectPrev() {
    ItemSelectorEntry* entry = FindItemById(selectedId);
    if (entry) {
        entry = (ItemSelectorEntry*)entry->GetPrev();
        while (!entry->enabled) {
            if (entry->GetPrev()) {
                entry = (ItemSelectorEntry*)entry->GetPrev();
            } else {
                while (entry->GetNext()) entry = (ItemSelectorEntry*)entry->GetNext();
            }
        }
        SelectItem(entry->id);
    }
}

// Selects the enabled entry after the selected one. The two tests in the loop are for the wrong neighbour (they should
// be GetNext and GetPrev), so it only works while an enabled entry follows.
void ItemSelector::SelectNext() {
    ItemSelectorEntry* entry = FindItemById(selectedId);
    if (entry) {
        entry = (ItemSelectorEntry*)entry->GetNext();
        while (!entry->enabled) {
            if (entry->GetPrev()) {
                entry = (ItemSelectorEntry*)entry->GetNext();
            } else {
                while (entry->GetNext()) entry = (ItemSelectorEntry*)entry->GetPrev();
            }
        }
        SelectItem(entry->id);
    }
}

void ItemSelector::SelectItem(int id) {
    selectedId = id;
    SelectionChanged();
}

// Returns null if no entry has this id.
ItemSelectorEntry* ItemSelector::FindItemById(int id) {
    for (ItemSelectorEntry* entry = (ItemSelectorEntry*)GetFirstChild(); entry; entry = (ItemSelectorEntry*)entry->GetNext()) {
        if (id == entry->id) return entry;
    }
    return 0;
}

// Makes an entry; no other code does. It is a guess, except for the class of the entry and the two constants.
extern "C" void ItemSelector__Dropped(ItemSelector* self, const char* text, int id)
{
    ItemSelectorEntry* entry = new ItemSelectorEntry;
    entry->id = id;
    entry->enabled = 1;
    entry->text.SetFont(0, 0.0f, -5.0f);
    entry->text.SetText(text);
    entry->text.AddChild(&entry->icon);
    self->frame.AddChild(&entry->text);
    self->AddChild(entry);
}
