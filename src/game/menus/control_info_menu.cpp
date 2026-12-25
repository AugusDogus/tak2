// Construction and destruction of the screen that shows what the pad buttons do.
#define OWNS_8004A4E4
#include "game/functions.h"
#include "game/menu.h"

ControlInfoMenu::ControlInfoMenu() {
    frame.AddChild(&list);
    frame.AddChild(&buttons[0]);
    frame.AddChild(&buttons[1]);
}

ControlInfoMenu::~ControlInfoMenu() { ReleaseTextures(); }
