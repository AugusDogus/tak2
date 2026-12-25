// DebugMenu, second part: raising the value of an entry, and the entries that show and edit a variable.
#include "game/functions.h"
#include "game/menu.h"

// While a value is edited: raises it by one step, not above the maximum, and runs the action of the menu.
void DebugMenu::FocusChild() {
    DebugMenu* item = (DebugMenu*)GetFocus();
    if (!item || !editing) {
        BaseMenu::FocusChild();
        return;
    }
    float delta = item->step;
    if (delta == 0.0f) delta = (item->maxValue - item->minValue) * 0.05f;
    float value = (float)atof(item->GetColumnText(1)) + delta;
    if (value > item->maxValue) value = item->maxValue;
    item->SetValueText(1, CMenuItem__Printf("%.4f", value));
    BaseMenu::Activate();
}

// Starts or ends editing if the entry has a value.
void DebugMenu::Confirm() {
    BaseMenu* item = GetFocus();
    if (item && item->GetColumnText(1)) {
        editing ^= 1;
        return;
    }
    BaseMenu::Confirm();
}

// Leaves the submenu. While a value is edited it lowers that by one step instead, through FocusParent, and ends editing.
void DebugMenu::Cancel() {
    BaseMenu::Cancel();
    editing = 0;
}

void DebugMenu::Hide() {
    GameMenu::Hide();
    editing = 0;
}

BaseMenu* DebugMenu::AddItem(const char* label) { return BaseMenu::AddItem(label); }

BaseMenu* DebugMenu::AddCommandItem(const char* label, const char* command) {
    return BaseMenu::AddCommandItem(label, command);
}

// AddCallbackItem with the callback and its first argument swapped.
BaseMenu* DebugMenu::AddCallbackItem(const char* label, int callbackArg, MenuCallback f, int arg) {
    return BaseMenu::AddCallbackItem(label, f, callbackArg, arg);
}

BaseMenu* DebugMenu::AddFunctionItem(const char* label, MenuFunction f) {
    return BaseMenu::AddFunctionItem(label, f);
}

BaseMenu* DebugMenu::AddFunctionWithArgItem(const char* label, MenuArgFunction f, int arg) {
    return BaseMenu::AddFunctionWithArgItem(label, f, arg);
}

BaseMenu* DebugMenu::AddMethodItem(const char* label, MenuTarget* o, MenuMethod m) {
    return BaseMenu::AddMethodItem(label, o, m);
}

BaseMenu* DebugMenu::AddMethodWithArgItem(const char* label, MenuTarget* o, MenuArgMethod m, int arg) {
    return BaseMenu::AddMethodWithArgItem(label, o, m, arg);
}

// The Add functions below make an entry that shows a variable in column 1.
DebugMenu* DebugMenu::AddBoolItem(const char* label, S32* p) {
    DebugMenu* item = (DebugMenu*)BaseMenu::AddItem(label);
    if (item) item->BindBool(1, p);
    return item;
}

DebugMenu* DebugMenu::AddU8Item(const char* label, U8* p) {
    DebugMenu* item = (DebugMenu*)BaseMenu::AddItem(label);
    if (item) item->BindU8(1, p);
    return item;
}

DebugMenu* DebugMenu::AddS8Item(const char* label, S8* p) {
    DebugMenu* item = (DebugMenu*)BaseMenu::AddItem(label);
    if (item) item->BindS8(1, p);
    return item;
}

DebugMenu* DebugMenu::AddU16Item(const char* label, U16* p) {
    DebugMenu* item = (DebugMenu*)BaseMenu::AddItem(label);
    if (item) item->BindU16(1, p);
    return item;
}

DebugMenu* DebugMenu::AddS16Item(const char* label, S16* p) {
    DebugMenu* item = (DebugMenu*)BaseMenu::AddItem(label);
    if (item) item->BindS16(1, p);
    return item;
}

DebugMenu* DebugMenu::AddU32Item(const char* label, U32* p) {
    DebugMenu* item = (DebugMenu*)BaseMenu::AddItem(label);
    if (item) item->BindU32(1, p);
    return item;
}

DebugMenu* DebugMenu::AddS32Item(const char* label, S32* p) {
    DebugMenu* item = (DebugMenu*)BaseMenu::AddItem(label);
    if (item) item->BindS32(1, p);
    return item;
}

DebugMenu* DebugMenu::AddFloatItem(const char* label, F32* p) {
    DebugMenu* item = (DebugMenu*)BaseMenu::AddItem(label);
    if (item) item->BindFloat(1, p);
    return item;
}

void DebugMenu::BindBool(int column, S32* p) {
    boolean.value = p;
    boolean.column = column;
}

void DebugMenu::BindU8(int column, U8* p) {
    u8.value = p;
    u8.column = column;
}

void DebugMenu::BindS8(int column, S8* p) {
    s8.value = p;
    s8.column = column;
}

void DebugMenu::BindU16(int column, U16* p) {
    u16.value = p;
    u16.column = column;
}

void DebugMenu::BindS16(int column, S16* p) {
    s16.value = p;
    s16.column = column;
}

void DebugMenu::BindU32(int column, U32* p) {
    u32.value = p;
    u32.column = column;
}

void DebugMenu::BindS32(int column, S32* p) {
    s32.value = p;
    s32.column = column;
}

void DebugMenu::BindFloat(int column, F32* p) {
    f32.value = p;
    f32.column = column;
}

// Also writes the variable bound to the column. A variable bound with BindBool is not written.
void DebugMenu::SetValueText(int column, const char* s) {
    BaseMenu::SetColumnText(column, s);
    if (u8.column == column) *u8.value = atoi(s);
    if (s8.column == column) *s8.value = atoi(s);
    if (u16.column == column) *u16.value = atoi(s);
    if (s16.column == column) *s16.value = atoi(s);
    if (u32.column == column) *u32.value = atoi(s);
    if (s32.column == column) *s32.value = atoi(s);
    if (f32.column == column) *f32.value = atof(s);
}

// The value of the variable bound to the column, else the text of the column. A variable bound with BindBool is not shown.
const char* DebugMenu::GetColumnText(int column) {
    if (u8.column == column && u8.value) return CMenuItem__Printf("%d", *u8.value);
    if (s8.column == column && s8.value) return CMenuItem__Printf("%d", *s8.value);
    if (u16.column == column && u16.value) return CMenuItem__Printf("%d", *u16.value);
    if (s16.column == column && s16.value) return CMenuItem__Printf("%d", *s16.value);
    if (u32.column == column && u32.value) return CMenuItem__Printf("%d", *u32.value);
    if (s32.column == column && s32.value) return CMenuItem__Printf("%d", *s32.value);
    if (f32.column == column && f32.value) return CMenuItem__Printf("%0.4f", *f32.value);
    return BaseMenu::GetColumnText(column);
}
