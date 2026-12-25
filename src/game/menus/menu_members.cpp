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
extern "C" void MainMenuItem__dtor(MainMenuItem* self, int flags)
{
    Destroy(self->unk_85C);
    Destroy(self->unk_6C0);
    Destroy(self->glow);
    Destroy(self->icon);
    Destroy(self->label);
    CMenuItem__dtor(self, flags);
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
extern "C" void MainMenuBase__dtor(MainMenuBase* self, int flags)
{
    DestroyMembers(self);
    DebugTextPager__dtor(self, flags);
}

// Destructor of MainMenu.
extern "C" void MainMenu__dtor(MainMenu* self, int flags)
{
    Destroy(self->cursor);
    Destroy(self->unk_34B54);
    Destroy(self->unk_349B8);
    Destroy(self->panel);
    Destroy(self->unk_34680);
    Destroy(self->unk_344E4);
    DestroyMembers(self);
    DebugTextPager__dtor(self, flags);
}

// ---- Memory card menus ----

// Destructor of PickGameMenu.
extern "C" void PickGameMenu__dtor(PickGameMenu* self, int flags)
{
    self->descriptionHints.ButtonHintBar::~ButtonHintBar();
    self->description.MenuList::~MenuList();
    self->games.MenuList::~MenuList();
    Destroy(self->title);
    MenuList__dtor(self, flags);
}

// Destructor of LoadGameMenu.
extern "C" void LoadGameMenu__dtor(LoadGameMenu* self, int flags)
{
    self->unk_51174.MenuList::~MenuList();
    self->unk_46668.MenuList::~MenuList();
    MemoryCardMenu__Destroy(self, flags);
}

// Destructor of SaveGameMenu.
extern "C" void SaveGameMenu__dtor(SaveGameMenu* self, int flags) { MemoryCardMenu__Destroy(self, flags); }

// Destructor of MemoryCardBootCheck.
extern "C" void MemoryCardBootCheck__dtor(MemoryCardBootCheck* self, int flags)
{
    Destroy(self->title);
    Destroy(self->background);
    MemoryCardMenu__Destroy(self, flags);
}

// ---- Screens of a level ----

// Destructor of PauseMenuList.
extern "C" void PauseMenuList__dtor(PauseMenuList* self, int flags) { MenuList__dtor(self, flags); }

// The camera line can only be shown after Setup.
void DebugOverlay::ShowCamera(int on)
{
    if (on && ready) cameraText.ShowSelf();
    else cameraText.HideSelf();
    showCamera = on && ready;
}

// Destructor of TitleScreen.
extern "C" void TitleScreen__dtor(TitleScreen* self, int flags)
{
    Destroy(self->pressStart);
    Destroy(self->logo);
    fn_8005F980(self, flags);
}
