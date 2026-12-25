// FullScreenMenu: base of the full-screen menus that are not menu items. Texture database, update and visibility.
#include "game/functions.h"
#include "game/menu.h"

// Leaves `visible` unset.
FullScreenMenu::FullScreenMenu() { textures = 0; }

FullScreenMenu::~FullScreenMenu() { ReleaseTextures(); }

void FullScreenMenu::Setup() {}

// Loads the texture database `name`. Returns 0 if that fails.
int FullScreenMenu::LoadTextures(const char* name) {
    ReleaseTextures();
    textures = (void*)dblLoad(name, 0, 0);
    if (!textures) return 0;
    return 1;
}

// Only forgets the database, does not free it.
void FullScreenMenu::ReleaseTextures() { textures = 0; }

void* FullScreenMenu::GetTextures() { return textures; }

// The update of the menu: polls the input while it is visible.
void FullScreenMenu::RefreshTexture() {
    if (IsVisible()) PollInput();
}

void FullScreenMenu::PollInput() {}

int FullScreenMenu::IsVisible() { return visible; }

int FullScreenMenu::IsHidden() { return visible ^ 1; }
