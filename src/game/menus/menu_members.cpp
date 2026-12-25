// Destructors of the menu screens, and small members of their classes.
#include "game/functions.h"
#include "game/menu.h"
#include "game/text.h"
#include "game/unit.h"
#include "game/inline/helpers.h"

// The compiler writes these in the whole unit.
#ifndef WHOLE_UNIT
// ---- Main menu ----

// Destructor of MainMenuItem.
extern "C" UNIT_INLINE void MainMenuItem__dtor(MainMenuItem* self, int flags)
{
    Destroy(self->body);
    Destroy(self->place);
    Destroy(self->glow);
    Destroy(self->icon);
    Destroy(self->label);
    CMenuItem__dtor(self, flags);
}

UNIT_INLINE int MainMenuItem::GetId() { return id; }

static inline void DestroyMembers(MainMenuBase* self)
{
    self->controlInfo.ControlInfoMenu::~ControlInfoMenu();
    self->audioOptions.AudioOptionsMenu::~AudioOptionsMenu();
    self->hints.ButtonHintBar::~ButtonHintBar();
    self->list.MainMenuList::~MainMenuList();
}

// Destructor of MainMenuBase.
extern "C" UNIT_INLINE void MainMenuBase__dtor(MainMenuBase* self, int flags)
{
    DestroyMembers(self);
    FullScreenMenu__dtor(self, flags);
}

// Destructor of MainMenu.
extern "C" UNIT_INLINE void MainMenu__dtor(MainMenu* self, int flags)
{
    Destroy(self->cursor);
    Destroy(self->extrasTopBar);
    Destroy(self->extrasTop);
    Destroy(self->panel);
    Destroy(self->backgroundRight);
    Destroy(self->backgroundLeft);
    DestroyMembers(self);
    FullScreenMenu__dtor(self, flags);
}

// ---- Memory card menus ----

// Destructor of PickGameMenu.
extern "C" UNIT_INLINE void PickGameMenu__dtor(PickGameMenu* self, int flags)
{
    self->descriptionHints.ButtonHintBar::~ButtonHintBar();
    self->description.MenuList::~MenuList();
    self->games.MenuList::~MenuList();
    Destroy(self->title);
    MenuList__dtor(self, flags);
}

// Destructor of LoadGameMenu.
extern "C" UNIT_INLINE void LoadGameMenu__dtor(LoadGameMenu* self, int flags)
{
    self->unk_51174.MenuList::~MenuList();
    self->unk_46668.MenuList::~MenuList();
    MemoryCardMenu__Destroy(self, flags);
}

// Destructor of SaveGameMenu.
extern "C" UNIT_INLINE void SaveGameMenu__dtor(SaveGameMenu* self, int flags) { MemoryCardMenu__Destroy(self, flags); }

// Destructor of MemoryCardBootCheck.
extern "C" UNIT_INLINE void MemoryCardBootCheck__dtor(MemoryCardBootCheck* self, int flags)
{
    Destroy(self->title);
    Destroy(self->background);
    MemoryCardMenu__Destroy(self, flags);
}

#endif

// ---- Screens of a level ----

// Destructor of PauseMenuList.
extern "C" UNIT_INLINE void PauseMenuList__dtor(PauseMenuList* self, int flags) { MenuList__dtor(self, flags); }

// The camera line can only be shown after Setup.
UNIT_INLINE void DebugOverlay::ShowCamera(int on)
{
    if (on && ready) cameraText.ShowSelf();
    else cameraText.HideSelf();
    showCamera = on && ready;
}

// Destructor of TitleScreen.
extern "C" UNIT_INLINE void TitleScreen__dtor(TitleScreen* self, int flags)
{
    Destroy(self->pressStart);
    Destroy(self->logo);
    MenuPage__dtor(self, flags);
}
