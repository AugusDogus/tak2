// Destructors and small members of the menu and text classes that the game's source had inline or left to the compiler, and
// the static constructor of the default font.
#include "game/functions.h"
#include "game/heap.h"
#include "game/menu.h"
#include "game/offset.h"
#include "game/text.h"

// Destroys a member without a virtual call.
static inline void Destroy(MenuItem& item) { item.MenuItem::~MenuItem(); }
static inline void Destroy(TextItem& item) { item.TextItem::~TextItem(); }
static inline void Destroy(ButtonHint& hint)
{
    Destroy(hint.label);
    Destroy(hint.icon);
    hint.MenuItem::~MenuItem();
}

// Destroys an array member of the object at self, last element first. The array must be reached from its owner, and only
// the destructor of a class that holds the array gives the loop of the original.
template <class T, int kOffset, int kCount> struct ArrayMember {
    char before[kOffset];
    T items[kCount];
    ~ArrayMember() {}
};
#define DESTROY_ARRAY(self, Owner, T, member, count) \
    ((ArrayMember<T, (int)&((Owner*)0)->member, count>*)(void*)(self))->~ArrayMember()

// Static construction and destruction of the default font, as the compiler writes it.
extern "C" void StaticInit__DefaultFont(int construct, int priority)
{
    if (priority == 0xffff) {
        if (construct) Font__Construct(&gDefaultFont);
        else Font__Destroy(&gDefaultFont, 2);
    }
}

// ---- Animators ----

// Destructor of UiByteAnimator.
extern "C" void UiByteAnimator__dtor(UiByteAnimator* self, int flags) { UiAnimator__dtor(self, flags); }

// Destructor of UiShortAnimator.
extern "C" void UiShortAnimator__dtor(UiShortAnimator* self, int flags) { UiAnimator__dtor(self, flags); }

// Destructor of UiUIntAnimator.
extern "C" void UiUIntAnimator__dtor(UiUIntAnimator* self, int flags) { UiAnimator__dtor(self, flags); }

// ---- MenuItem ----

int MenuItem::HasShadow() { return props.shadow.on; }

float MenuItem::GetScaleX() { return props.scale.x; }

float MenuItem::GetScaleY() { return props.scale.y; }

float MenuItem::GetRed() { return props.color.r; }

float MenuItem::GetGreen() { return props.color.g; }

float MenuItem::GetBlue() { return props.color.b; }

float MenuItem::GetRotation() { return props.rotation; }

// ---- TextItem and its effects ----

void TextItem::TextItem_v130(float s) { SetSpacing(s); }

void TextItem::TextItem_v131(float w) { SetWrapWidth(w); }

extern "C" {
extern char TextEffect__vtable[];         // vtable of TextEffect
}

// Destructor of TwirlTextEffect.
extern "C" void TwirlTextEffect__dtor(TwirlTextEffect* self, int flags)
{
    self->anim.UiAnimator::~UiAnimator();
    OFF(void*, self, 0) = TextEffect__vtable;
    if (flags & 1) Heap_Delete(self);
}

// Destructor of ArcTextEffect.
extern "C" void ArcTextEffect__dtor(ArcTextEffect* self, int flags)
{
    OFF(void*, self, 0) = TextEffect__vtable;
    if (flags & 1) Heap_Delete(self);
}

// ---- Building blocks of the menus ----

// Destructor of ButtonHint.
extern "C" void ButtonHint__dtor(ButtonHint* self, int flags)
{
    Destroy(self->label);
    Destroy(self->icon);
    CMenuItem__dtor(self, flags);
}

void ButtonHint::SetLabelSide(int side) { labelSide = side; }

// Destructor of ScrollBar.
extern "C" void ScrollBar__dtor(ScrollBar* self, int flags)
{
    Destroy(self->thumb);
    Destroy(self->bottomCap);
    Destroy(self->topCap);
    Destroy(self->track);
    CMenuItem__dtor(self, flags);
}

// Destructor of ButtonHintBar.
extern "C" void ButtonHintBar__dtor(ButtonHintBar* self, int flags)
{
    DESTROY_ARRAY(self, ButtonHintBar, ButtonHint, hints, ButtonHintBar::kHints);
    CMenuItem__dtor(self, flags);
}

// ---- Tree nodes and text menus ----

// GetTypeName of EzNode, BaseMenu, GameMenu and DebugMenu.
extern "C" const char* EzNode__GetTypeName(EzNode* self) { return "EzNode"; }

EzNode* EzNode::Create() { return new EzNode; }

extern "C" const char* BaseMenu__GetTypeName(BaseMenu* self) { return "BaseMenu"; }

EzNode* BaseMenu::Create() { return new BaseMenu; }

extern "C" const char* GameMenu__GetTypeName(GameMenu* self) { return "GameMenu"; }

EzNode* GameMenu::Create() { return new GameMenu; }

extern "C" const char* DebugMenu__GetTypeName(DebugMenu* self) { return "DebugMenu"; }

EzNode* DebugMenu::Create() { return new DebugMenu; }

// Destructor of ItemSelectorEntry.
extern "C" void ItemSelectorEntry__dtor(ItemSelectorEntry* self, int flags)
{
    Destroy(self->icon);
    Destroy(self->text);
    EzNode__dtor(self, flags);
}

// ---- Lists and panels ----

// Destructor of MenuListEntry.
extern "C" void MenuListEntry__dtor(MenuListEntry* self, int flags)
{
    DESTROY_ARRAY(self, MenuListEntry, MenuItem, icons, 2);
    Destroy(self->text);
    EzNode__dtor(self, flags);
}

void MenuList::SetUserData(void* arg) { userData = arg; }

void* MenuList::GetUserData() { return userData; }

// Destructor of MessagePanel.
extern "C" void MessagePanel__dtor(MessagePanel* self, int flags)
{
    Destroy(self->button);
    Destroy(self->message);
    MenuPanel__dtor(self, flags);
}

// Destructor of TextPanel.
extern "C" void TextPanel__dtor(TextPanel* self, int flags)
{
    DESTROY_ARRAY(self, TextPanel, ButtonHint, buttons, 4);
    DESTROY_ARRAY(self, TextPanel, TextItem, texts, 8);
    MenuPanel__dtor(self, flags);
}

TextEffect::~TextEffect() {}

// Entry of the constructor table.
extern "C" void GlobalCtor__DefaultFont() { StaticInit__DefaultFont(1, 0xffff); }

// Entry of the destructor table.
extern "C" void GlobalDtor__DefaultFont() { StaticInit__DefaultFont(0, 0xffff); }
