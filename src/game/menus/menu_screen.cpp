// MenuScreen, the base of the full-screen item trees, and the destructor of the screen with the debug menu.
#include "game/functions.h"
#include "game/menu.h"

MenuScreen::MenuScreen() { MenuItem::Reset(); }

MenuScreen::~MenuScreen() {}

void MenuScreen::Setup() {}

DebugMenuScreen::~DebugMenuScreen() {}
