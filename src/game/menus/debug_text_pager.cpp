// DebugTextPager: base of the full-screen menus that are not menu items. Texture database, update and visibility.
#define OWNS_802D8A88
#include "game/functions.h"
#include "game/menu.h"

// Leaves `visible` unset.
DebugTextPager::DebugTextPager() { textures = 0; }

DebugTextPager::~DebugTextPager() { ReleaseResource(); }

void DebugTextPager::Setup() {}

// Loads the texture database `name`. Returns 0 if that fails.
int DebugTextPager::LoadResource(const char* name) {
    ReleaseResource();
    textures = (void*)dblLoad(name, 0, 0);
    if (!textures) return 0;
    return 1;
}

// Only forgets the database, does not free it.
void DebugTextPager::ReleaseResource() { textures = 0; }

void* DebugTextPager::GetResource() { return textures; }

// The update of the menu: polls the input while it is visible.
void DebugTextPager::RefreshTexture() {
    if (IsVisible()) PollInput();
}

void DebugTextPager::PollInput() {}

int DebugTextPager::IsVisible() { return visible; }

int DebugTextPager::IsHidden() { return visible ^ 1; }
