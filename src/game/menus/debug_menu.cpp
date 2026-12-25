// DebugMenu, first part: construction, moving the cursor, and lowering the value of an entry.
#define OWNS_802C9408
#include "game/functions.h"
#include "game/menu.h"

DebugMenu::DebugMenu() {
    if (!lbl_80405930) lbl_80405930 = this;
    editing = 0;
    minValue = 0.0f;
    maxValue = 1.0f;
    step = 0.0f;
    boolean.value = 0;
    u8.value = 0;
    s8.value = 0;
    u16.value = 0;
    s16.value = 0;
    u32.value = 0;
    s32.value = 0;
    f32.value = 0;
    boolean.column = -1;
    u8.column = -1;
    s8.column = -1;
    u16.column = -1;
    s16.column = -1;
    u32.column = -1;
    s32.column = -1;
    f32.column = -1;
}

DebugMenu::~DebugMenu() {
    if (lbl_80405930 == this) lbl_80405930 = 0;
}

void DebugMenu::FocusPrev() {
    if (!editing) BaseMenu::FocusPrev();
}

void DebugMenu::FocusNext() {
    if (!editing) BaseMenu::FocusNext();
}

// While a value is edited: lowers it by one step, not below the minimum, and runs the action of the menu.
void DebugMenu::FocusParent() {
    DebugMenu* item = (DebugMenu*)GetFocus();
    if (!item || !editing) {
        BaseMenu::FocusParent();
        return;
    }
    float delta = item->step;
    if (delta == 0.0f) delta = (item->maxValue - item->minValue) * 0.05f;
    float value = (float)atof(item->GetColumnText(1)) - delta;
    if (value < item->minValue) value = item->minValue;
    item->SetValueText(1, CMenuItem__Printf("%.4f", value));
    BaseMenu::Activate();
}
