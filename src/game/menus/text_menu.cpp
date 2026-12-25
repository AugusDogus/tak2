// The text menus: BaseMenu, a tree of entries with actions, a cursor and columns of text, and GameMenu, which draws one
// as 18 slanted rows. Before them the screen with the debug menu.
#define OWNS_802C9408
#include "game/functions.h"
#include "game/menu.h"

extern "C" {
void CallMethod(MenuTarget* target, MenuMethod method) asm("CallMethod_802C77CC");
void CallMethodWithArg(MenuTarget* target, MenuArgMethod method, int arg) asm("CallMethodWithArg_802C7780");
int StrGreater(const char* a, const char* b) asm("EzString__StrGreater");
int StrCompare(const char* a, const char* b) asm("EzString__StrCompare");
}

typedef void (BaseMenu::*SetMethodWithThirdArg)(MenuTarget* o, MenuArgMethod m, int arg);

void DebugMenuScreen::Setup() {
    menu.LoadTextures("menutex.dbl");
    menu.BuildRows();
    text.SetPos(624.0f, 8.0f);
    text.SetPivot(1.0f, 0.0f);
    AddChild(&text);
}

void DebugMenuScreen::Draw() {
    MenuItem::Draw();
    menu.Draw();
}

BaseMenu::BaseMenu() {
    buildMenu = this;
    lastItem = this;
    current = this;
    activations = 0;
    focus = 0;
    previousFocus = 0;
    BaseMenu::ResetState();
}

BaseMenu::~BaseMenu() { BaseMenu::DestroyChildren(); }

void BaseMenu::DestroyChildren() {
    while (firstChild) delete firstChild;
}

BaseMenu* BaseMenu::AddItem(const char* label) {
    BaseMenu* item = (BaseMenu*)Create();
    if (item) item->SetText(label);
    buildMenu->AddChild(item);
    if (item) lastItem = item;
    return item;
}

BaseMenu* BaseMenu::AddCallbackItem(const char* label, MenuCallback f, int callbackArg, int arg) {
    BaseMenu* item = AddItem(label);
    if (item) item->SetCallback(f, callbackArg, arg);
    return item;
}

BaseMenu* BaseMenu::AddLabelItem(const char* label, const char* command) {
    BaseMenu* item = AddItem(label);
    if (item) item->SetCommand(command);
    return item;
}

BaseMenu* BaseMenu::AddFunctionItem(const char* label, MenuFunction f) {
    BaseMenu* item = AddItem(label);
    if (item) item->SetFunction(f);
    return item;
}

BaseMenu* BaseMenu::AddFunctionWithArgItem(const char* label, MenuArgFunction f, int arg) {
    BaseMenu* item = AddItem(label);
    if (item) item->SetFunctionWithArg(f, arg);
    return item;
}

BaseMenu* BaseMenu::AddMethodItem(const char* label, MenuTarget* o, MenuMethod m) {
    BaseMenu* item = AddItem(label);
    if (item) item->SetMethod(o, m);
    return item;
}

// Passes an argument that SetMethodWithArg does not take: the action runs with 0.
BaseMenu* BaseMenu::AddMethodWithArgItem(const char* label, MenuTarget* o, MenuArgMethod m, int arg) {
    BaseMenu* item = AddItem(label);
    if (item) (item->*(SetMethodWithThirdArg)&BaseMenu::SetMethodWithArg)(o, m, arg);
    return item;
}

void BaseMenu::SetCommand(const char* s) { command.Assign(s); }

// A null function leaves the old one in place.
void BaseMenu::SetCallback(MenuCallback f, int callbackArg, int arg) {
    this->arg = arg;
    if (f) callback = f;
    this->callbackArg = callbackArg;
}

void BaseMenu::SetFunction(MenuFunction f) {
    ResetState();
    function = f;
}

void BaseMenu::SetFunctionWithArg(MenuArgFunction f, int arg) {
    ResetState();
    argFunction = f;
    this->arg = arg;
}

void BaseMenu::SetMethod(MenuTarget* o, MenuMethod m) {
    ResetState();
    target = o;
    method = m;
}

void BaseMenu::SetMethodWithArg(MenuTarget* o, MenuArgMethod m) {
    ResetState();
    target = o;
    argMethod = m;
}

void BaseMenu::ResetState() {
    target = 0;
    arg = 0;
    argFunction = 0;
    function = 0;
    argMethod = 0;
    callback = 0;
    callbackArg = 0;
    method = 0;
}

void BaseMenu::Execute() {
    lbl_80405928 = this;
    if (target) {
        if (method) CallMethod(target, method);
        if (argMethod) CallMethodWithArg(target, argMethod, arg);
    } else {
        if (function) CallFunction((void*)function);
        if (argFunction) CallFunctionWithArg((void*)argFunction, arg);
        if (callback) callback(callbackArg, arg);
    }
    command.EzString_v08();
    if (lbl_80405928 == this) lbl_80405928 = 0;
}

void BaseMenu::BeginSubmenu() { buildMenu = lastItem; }

void BaseMenu::EndSubmenu() {
    lastItem = buildMenu;
    if (buildMenu && buildMenu->parent) buildMenu = (BaseMenu*)buildMenu->parent;
}

void BaseMenu::SetText(const char* s) { SetColumnText(0, s); }

void BaseMenu::SetColumnText(int i, const char* s) { columns[i].Assign(s); }

const char* BaseMenu::GetColumnText(int i) { return columns[i].EzString_v08(); }

void BaseMenu::ClearColumn(int i) { columns[i].EzString_v04(); }

void BaseMenu::ClearAllColumns() {
    for (int i = 0; i < 8; i++) ClearColumn(i);
}

// Insertion sort of the children by the text of a column.
void BaseMenu::SortByColumn(int i) {
    BaseMenu* a = (BaseMenu*)GetChildAt(0);
    BaseMenu* b = (BaseMenu*)GetChildAt(1);
    while (a && b) {
        const char* textA = a->GetColumnText(i);
        const char* textB = b->GetColumnText(i);
        if (StrGreater(textA, textB)) {
            b->InsertAfter(a);
            if (b->GetPrev()) {
                a = (BaseMenu*)b->GetPrev();
                continue;
            }
        } else {
            a = b;
        }
        b = (BaseMenu*)a->GetNext();
    }
}

void BaseMenu::Activate() {
    activations++;
    Execute();
}

int BaseMenu::ConsumeActivation() {
    if (activations <= 0) return 0;
    activations--;
    return 1;
}

// Before the first entry the cursor goes to the last one.
void BaseMenu::FocusPrev() {
    GetFocus();
    if (focus) {
        if (focus->prev) {
            SetFocus((BaseMenu*)focus->prev);
        } else {
            while (focus->next) SetFocus((BaseMenu*)focus->next);
        }
    }
}

// After the last entry the cursor goes to the first one.
void BaseMenu::FocusNext() {
    GetFocus();
    if (focus) {
        if (focus->next) {
            SetFocus((BaseMenu*)focus->next);
        } else {
            while (focus->prev) SetFocus((BaseMenu*)focus->prev);
        }
    }
}

// Closes the submenu.
void BaseMenu::FocusParent() {
    if (current && current->parent) SetFocus(current);
}

// Opens the submenu of the selected entry.
void BaseMenu::FocusChild() {
    if (focus && focus->firstChild) SetFocus((BaseMenu*)focus->firstChild);
}

void BaseMenu::Confirm() {
    BaseMenu* item = GetFocus();
    if (item) item->Activate();
    FocusChild();
}

void BaseMenu::BaseMenu_v47() { FocusParent(); }

void BaseMenu::BaseMenu_v48() {}

void BaseMenu::FocusRoot() {
    while (current && current->parent) SetFocus(current);
}

// The menu that holds the entry becomes the open one.
void BaseMenu::SetFocus(BaseMenu* item) {
    previousFocus = focus;
    focus = item;
    if (item) current = (BaseMenu*)item->parent;
}

BaseMenu* BaseMenu::GetCurrentMenu() { return current; }

// Selects the first entry of the open menu if there is no selection yet.
BaseMenu* BaseMenu::GetFocus() {
    if (!focus && current) SetFocus((BaseMenu*)current->firstChild);
    return focus;
}

BaseMenu* BaseMenu::GetPreviousFocus() { return previousFocus; }

int BaseMenu::IsSelectable() {
    int selectable;
    if (argFunction || function || argMethod || method || callback || command.EzString_v08())
        selectable = 1;
    else
        selectable = 0;
    return selectable;
}
GameMenu::GameMenu() {
    shown = 0;
    textures = 0;
    ownTextures = 0;
    for (int i = 0; i < kRows; i++) {
        rowBacks[i] = 0;
        rowBars[i] = 0;
        rowFills[i] = 0;
        rowTexts[i] = 0;
        rowScales[i] = 0;
        rowBlends[i] = 0;
    }
    lbl_8040592C += sizeof(GameMenu);
}

GameMenu::~GameMenu() {
    GameMenu::ReleaseTextures();
    for (int i = 0; i < kRows; i++) {
        delete rowTexts[i];
        delete rowBacks[i];
        delete rowBars[i];
        delete rowFills[i];
        delete rowScales[i];
        delete rowBlends[i];
    }
    lbl_8040592C -= sizeof(GameMenu);
}

void* GameMenu::LoadTextures(const char* name) {
    ReleaseTextures();
    ownTextures = (void*)dblLoad(name, 0, 0);
    if (ownTextures) textures = ownTextures;
    return ownTextures;
}

int GameMenu::ReleaseTextures() {
    if (textures == ownTextures) textures = 0;
    if (ownTextures) Database__UnloadFile(ownTextures, 0);
    ownTextures = 0;
    return 0;
}

void GameMenu::SetTextures(void* textures) { this->textures = textures; }

void* GameMenu::GetTextures() { return textures; }

// Makes the rows and their animators. The left and right edges of the rows follow a sine curve. The rows unfold one
// after the other.
void GameMenu::BuildRows() {
    float gap = 2.0f;
    float height = 22.0f;
    float span = (gap + height) * 16.0f;
    float start = 0.0f;
    root.SetLayer(0xC000);
    float y = 0.0f;
    root.SetPos(30.0f, 30.0f);
    for (int i = 0; i < kRows; i++) {
        float bottom = y + height;
        float topShift = sinf(Rad(y * 135.0f / span + 180.0f)) * 35.0f;
        float bottomShift = sinf(Rad(bottom * 135.0f / span + 180.0f)) * 35.0f;
        float shift = topShift;
        if (shift < bottomShift) shift = bottomShift;

        if (!rowBacks[i]) rowBacks[i] = new MenuItem;
        rowBacks[i]->Init(textures, 0, 0, 1, 1);
        rowBacks[i]->SetSize(47.0f, height);
        rowBacks[i]->SetPos(0.0f, y);
        rowBacks[i]->SetCornerOffset(1, topShift, 0.0f);
        rowBacks[i]->SetCornerOffset(2, bottomShift, 0.0f);
        rowBacks[i]->SetColorRGBA8(0, 0, 0, 0);
        rowBacks[i]->SetParent(&root);

        if (!rowBars[i]) rowBars[i] = new MenuItem;
        rowBars[i]->Init(textures, 0, 0, 1, 1);
        rowBars[i]->SetSize(192.0f, rowBacks[i]->props.height);
        rowBars[i]->SetPos(rowBacks[i]->props.width + 2.0f, 0.0f);
        rowBars[i]->SetCornerOffset(0, topShift, 0.0f);
        rowBars[i]->SetCornerOffset(1, topShift * 3.0f, 0.0f);
        rowBars[i]->SetCornerOffset(2, bottomShift * 3.0f, 0.0f);
        rowBars[i]->SetCornerOffset(3, bottomShift, 0.0f);
        rowBars[i]->SetColorRGBA8(0, 0, 0, 0x40);
        rowBars[i]->SetParent(rowBacks[i]);

        if (!rowFills[i]) rowFills[i] = new MenuItem;
        rowFills[i]->Init(textures, 0, 0, 1, 1);
        rowFills[i]->SetSize(8.0f, height);
        rowFills[i]->SetPos(rowBars[i]->props.width + 2.0f, 0.0f);
        rowFills[i]->SetCornerOffset(0, topShift * 3.0f, 0.0f);
        rowFills[i]->SetCornerOffset(1, topShift * 3.0f, 0.0f);
        rowFills[i]->SetCornerOffset(2, bottomShift * 3.0f, 0.0f);
        rowFills[i]->SetCornerOffset(3, bottomShift * 3.0f, 0.0f);
        rowFills[i]->SetColor(0.0f, 0.0f, 0.0f, 1.0f);
        rowFills[i]->SetParent(rowBars[i]);

        if (!rowTexts[i]) rowTexts[i] = new TextItem;
        rowTexts[i]->SetPos(shift + 2.0f, 0.0f);
        rowTexts[i]->SetLineHeight(rowBars[i]->props.height);
        rowTexts[i]->SetParent(rowBars[i]);
        y = y + rowBacks[i]->props.height + 2.0f;

        if (!rowScales[i]) rowScales[i] = new UiAnimator;
        rowScales[i]->SetTarget(&rowBacks[i]->props.scale.y);
        rowScales[i]->SetKey(start, 0.0f);
        rowScales[i]->SetKey(start + 0.1f, 1.0f);

        if (!rowBlends[i]) rowBlends[i] = new UiAnimator;
        rowBlends[i]->SetHoldRange(0.0f, 0.2f, 1.0f);
        rowBlends[i]->SetKey(0.4f, 0.0f);
        start += 0.025f;
    }
    pulse.SetHoldRange(0.0f, 0.3f, 128.0f);
    pulse.SetHoldRange(0.4f, 0.7f, 255.0f);
    pulse.SetKey(0.8f, 128.0f);
    pulse.Restart(1);
    Hide();
}

// Updates the rows from the entries of the open menu and draws them. The fill of an entry with a value in column 1 is
// 8 to 108 wide: it shows the value itself (0 to 1), or for a DebugMenu its place between the limits. There is no check
// for more entries than rows.
void GameMenu::Draw() {
    if (!shown) return;
    BaseMenu* menu = GetCurrentMenu();
    if (menu) {
        BaseMenu* item = (BaseMenu*)menu->GetFirstChild();
        int count = menu->GetChildCount();
        int i;
        for (i = 0; i < count; i++) {
            if (rowBacks[i] && rowBars[i] && rowFills[i] && rowTexts[i]) {
                rowBacks[i]->ShowSelf();
                rowBars[i]->ShowSelf();
                rowTexts[i]->ShowSelf();
                if (item->GetColumnText(1))
                    rowTexts[i]->SetText(CMenuItem__Printf("%s (%s)", item->GetColumnText(0), item->GetColumnText(1)));
                else
                    rowTexts[i]->SetText(item->GetColumnText(0));
                rowFills[i]->SetColorRGBA8(0, 0, 0, 0x80);
                if (item == GetFocus()) {
                    if (item->ConsumeActivation()) rowBlends[i]->Restart(0);
                    rowBacks[i]->SetColorRGBA8(0x60, 0, 0, 0xC0);
                    rowBars[i]->SetColorRGBA8(0x60, 0, 0, 0xC0);
                    if (editing) {
                        rowBacks[i]->SetColorRGBA8(0, 0, 0, 0xFF);
                        rowBars[i]->SetColorRGBA8(0, 0, 0, 0xFF);
                        rowFills[i]->SetColorRGBA8(0, 0, 0, 0xFF);
                    }
                } else {
                    rowTexts[i]->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
                    rowBacks[i]->SetColorRGBA8(0, 0, 0xC0, 0);
                    rowBars[i]->SetColorRGBA8(0, 0, 0xC0, 0x80);
                }
                rowBars[i]->BlendColor(1.0f, 1.0f, 0.0f, 1.0f, rowBlends[i]->GetValue());
                if (item->GetColumnText(1)) {
                    if (StrCompare("DebugMenu", item->GetTypeName()) == 0) {
                        float minValue = ((DebugMenu*)item)->minValue;
                        float range = ((DebugMenu*)item)->maxValue - minValue;
                        rowFills[i]->SetSize(((float)atof(item->GetColumnText(1)) - minValue) * 100.0f / range + 8.0f, rowFills[i]->GetHeight());
                        rowFills[i]->SetLayer(-100);
                    } else {
                        rowFills[i]->SetSize((float)atof(item->GetColumnText(1)) * 100.0f + 8.0f, rowFills[i]->GetHeight());
                    }
                    rowFills[i]->ShowSelf();
                } else {
                    rowFills[i]->HideSelf();
                }
            }
            item = (BaseMenu*)item->GetNext();
        }
        for (i = count; i < kRows; i++) {
            if (rowBacks[i] && rowBars[i] && rowFills[i] && rowTexts[i]) {
                rowBacks[i]->HideSelf();
                rowBars[i]->ShowSelf();
                rowFills[i]->HideSelf();
                rowTexts[i]->HideSelf();
                rowBars[i]->SetColorRGBA8(0, 0, 0, 0x40);
            }
        }
    }
    root.Draw();
}

void GameMenu::Show() {
    for (int i = 0; i < kRows; i++) {
        if (rowBacks[i] && rowBars[i] && rowFills[i] && rowTexts[i]) {
            rowBacks[i]->ShowSelf();
            rowBars[i]->ShowSelf();
            rowFills[i]->ShowSelf();
            rowTexts[i]->ShowSelf();
            if (rowScales[i]) rowScales[i]->Restart(0);
        }
    }
    shown = 1;
}

// Draws the hidden rows once, so that their screen quads go away.
void GameMenu::Hide() {
    for (int i = 0; i < kRows; i++) {
        rowBacks[i]->HideSelf();
        rowBars[i]->HideSelf();
        rowFills[i]->HideSelf();
        rowTexts[i]->HideSelf();
    }
    root.Draw();
    shown = 0;
}

// The rows unfold again when another menu opens.
void GameMenu::SetFocus(BaseMenu* item) {
    if (current != item->parent) {
        for (int i = 0; i < kRows; i++) rowScales[i]->Restart(0);
    }
    BaseMenu::SetFocus(item);
}

void GameMenu::Activate() { BaseMenu::Activate(); }
