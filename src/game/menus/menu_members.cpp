// Destructors and small members of the menu screens that the game's source had inline or left to the compiler.
#define OWNS_8017FF88
#include "game/functions.h"
#include "game/menu.h"
#include "game/text.h"

// Destroys a member without a virtual call.
static inline void Destroy(MenuItem& item) { item.MenuItem::~MenuItem(); }
static inline void Destroy(TextItem& item) { item.TextItem::~TextItem(); }

// ---- Main menu ----

// Destructor of MainMenuItem.
extern "C" void fn_80181E00(MainMenuItem* self, int flags)
{
    Destroy(self->unk_85C);
    Destroy(self->unk_6C0);
    Destroy(self->glow);
    Destroy(self->icon);
    Destroy(self->label);
    CMenuItem_dtor(self, flags);
}

int MainMenuItem::GetId() { return id; }

static inline void DestroyMembers(MainMenuBase* self)
{
    self->controlInfo.ControlInfoMenu::~ControlInfoMenu();
    self->audioOptions.AudioOptionsMenu::~AudioOptionsMenu();
    self->hints.ButtonHintBar::~ButtonHintBar();
    self->list.MainMenuList::~MainMenuList();
}

// Destructor of MainMenuBase.
extern "C" void fn_80181E7C(MainMenuBase* self, int flags)
{
    DestroyMembers(self);
    fn_802D96D0(self, flags);
}

// Destructor of MainMenu.
extern "C" void fn_80181F2C(MainMenu* self, int flags)
{
    Destroy(self->cursor);
    Destroy(self->unk_34B54);
    Destroy(self->unk_349B8);
    Destroy(self->panel);
    Destroy(self->unk_34680);
    Destroy(self->unk_344E4);
    DestroyMembers(self);
    fn_802D96D0(self, flags);
}

// ---- Memory card menus ----

// Destructor of PickGameMenu.
extern "C" void fn_80182028(PickGameMenu* self, int flags)
{
    self->descriptionHints.ButtonHintBar::~ButtonHintBar();
    self->description.MenuList::~MenuList();
    self->games.MenuList::~MenuList();
    Destroy(self->title);
    fn_802CE3F8(self, flags);
}

// Destructor of LoadGameMenu.
extern "C" void fn_801820DC(LoadGameMenu* self, int flags)
{
    self->unk_51174.MenuList::~MenuList();
    self->unk_46668.MenuList::~MenuList();
    fn_80043D10(self, flags);
}

// Destructor of SaveGameMenu.
extern "C" void fn_80182134(SaveGameMenu* self, int flags) { fn_80043D10(self, flags); }

// Destructor of MemoryCardBootCheck.
extern "C" void fn_80182154(MemoryCardBootCheck* self, int flags)
{
    Destroy(self->title);
    Destroy(self->background);
    fn_80043D10(self, flags);
}

// ---- Screens of a level ----

// Destructor of PauseMenuList.
extern "C" void fn_801821A8(PauseMenuList* self, int flags) { fn_802CE3F8(self, flags); }

// The camera line can only be shown after Setup.
void DebugOverlay::ShowCamera(int on)
{
    if (on && ready) cameraText.ShowSelf();
    else cameraText.HideSelf();
    showCamera = on && ready;
}

// Destructor of TitleScreen.
extern "C" void fn_80182240(TitleScreen* self, int flags)
{
    Destroy(self->pressStart);
    Destroy(self->logo);
    fn_8005F980(self, flags);
}
