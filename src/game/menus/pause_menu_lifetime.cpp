// PauseMenu, the screen of a level: construction, destruction, and the title screen inside it.
#define OWNS_800554B4
#include "game/functions.h"
#include "game/heap.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/offset.h"
#include "game/world.h"

extern "C" {
extern char lbl_8036F350[];                 // vtable of PauseMenu
extern char lbl_8036FEC8[];                 // vtable of PauseMenuList
}

inline void* operator new(unsigned, void* place) { return place; }

static inline void ConstructPauseMenuList(PauseMenuList* list) {
    new (list) MenuList;
    OFF(char*, list, 0x198) = lbl_8036FEC8;
}

// Constructor of PauseMenu. As a member it would put a copy of the destructor of PauseMenuList into this file.
extern "C" PauseMenu* fn_80058290(PauseMenu* self) {
    new (self) MenuScreen;
    OFF(char*, self, 0x198) = lbl_8036F350;
    new (&self->tint) MenuItem;
    new (&self->unk_348) ItemSelector;
    new (&self->shopList) MenuList;
    ConstructPauseMenuList(&self->pauseList);
    new (&self->banner) MenuItem;
    ConstructPauseMenuList(&self->optionsList);
    new (&self->healthFrame) MenuItem;
    new (&self->healthFill) MenuItem;
    new (&self->healthIcon) MenuItem;
    new (&self->recordBanner) MenuItem;
    new (&self->alchemy) AlchemyCardMenu;
    new (&self->unk_2B8F8) MessagePanel;
    new (&self->audioOptions) AudioOptionsMenu;
    new (&self->controlInfo) ControlInfoMenu;
    new (&self->messageBox) MenuList;
    new (&self->unk_6CA34) MenuItem;
    new (&self->unk_6CBD0) MenuItem;
    new (&self->unk_6CD6C) MenuItem;
    new (&self->unk_6CF38) TextItem;
    new (&self->unk_6D124) TextItem;
    new (&self->unk_6D310) TextItem;
    new (&self->unk_6D4FC) TextItem;
    new (&self->warpDialog) TextPanel;
    new (&self->hintBox) MenuList;
    new (&self->unk_802E4) MenuList;
    self->unk_6CF20 = 1;
    self->titleScreen = 0;
    self->warps = 0;
    self->repeatUp = 0.0f;
    self->repeatDown = 0.0f;
    self->repeatRight = 0.0f;
    self->repeatLeft = 0.0f;
    self->unk_8AE00 = -1;
    return self;
}

PauseMenu::~PauseMenu() {
    PauseMenu::Shutdown();
    if (warps) MemFree(warps);
}

void PauseMenu::Shutdown() {
    CloseTitleScreen();
    PauseMenu_v107();
    PauseMenu_v109();
    pauseList.ClearItems();
}

// Creates the title screen in the main menu level.
void PauseMenu::OpenTitleScreen() {
    if (gWorld->setup->level == LEVEL_INTRO) titleScreen = new TitleScreen;
    if (titleScreen) titleScreen->Setup();
    AddChild(titleScreen);
}

void PauseMenu::CloseTitleScreen() {
    delete titleScreen;
    titleScreen = 0;
}

void PauseMenu::CloseShopList() { shopList.Transition(0.2f, 0); }
