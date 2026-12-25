// Buttons of the menus: what a player pressed or holds, and START for joining and pausing.
#define OWNS_8003CD38
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

// A button that no GameCube controller has, so its key is never set.
enum { kKeySelect = 14 };

extern "C" {
extern S32 lbl_80404E98;                // the menus take input

int MenuInput__StartPressed(int player);
}

static inline int MenuKeyPressed(int player, int key) {
    InputDevice* device = gInput->GetPlayerDevice(player);
    int pressed = device->IsPressed(key);
    int on = 0;
    if (pressed) on = 1;
    return on;
}

static inline int MenuKeyDown(int player, int key) {
    InputDevice* device = gInput->GetPlayerDevice(player);
    int on = 0;
    if (device->IsDown(key)) on = 1;
    return on;
}

// 1 if the menus take input. While they do not, all the functions below return 0.
extern "C" int MenuInput__IsEnabled() { return lbl_80404E98; }

// Up was pressed in this frame.
extern "C" int MenuInput__UpPressed(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyPressed(player, PADKEY_UP);
}

// Up is held.
extern "C" int MenuInput__UpHeld(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyDown(player, PADKEY_UP);
}

extern "C" int MenuInput__DownPressed(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyPressed(player, PADKEY_DOWN);
}

extern "C" int MenuInput__DownHeld(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyDown(player, PADKEY_DOWN);
}

extern "C" int MenuInput__LeftPressed(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyPressed(player, PADKEY_LEFT);
}

extern "C" int MenuInput__LeftHeld(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyDown(player, PADKEY_LEFT);
}

extern "C" int MenuInput__RightPressed(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyPressed(player, PADKEY_RIGHT);
}

extern "C" int MenuInput__RightHeld(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyDown(player, PADKEY_RIGHT);
}

// A was pressed: choose the entry.
extern "C" int MenuInput__SelectPressed(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    return MenuKeyPressed(player, PADKEY_A);
}

// B was pressed, without A: go back. Needs a loaded level (the main menu is one too).
extern "C" int MenuInput__CancelPressed(int player) {
    if (MenuInput__IsEnabled()) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        if (gWorld && device->IsPressed(PADKEY_B) && !device->IsPressed(PADKEY_A)) return 1;
    }
    return 0;
}

// B is held. Needs a loaded level (the main menu is one too).
extern "C" int MenuInput__CancelHeld(int player) {
    if (MenuInput__IsEnabled()) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        if (gWorld && device->IsDown(PADKEY_B)) return 1;
    }
    return 0;
}

// START on the title screen. A player without a device gets the first free one on which START is pressed.
extern "C" int MenuInput__JoinPressed(int player) {
    if (!MenuInput__IsEnabled()) return 0;
    if (gInput->HasDevice(player)) return MenuInput__StartPressed(player);
    for (unsigned i = 0; i < gInput->GetNumDevices(); i++) {
        if (gInput->IsDeviceAssigned(i)) continue;
        InputDevice* device = gInput->GetDevice(i);
        if (!device->IsConnected()) continue;
        if (device->IsPressed(PADKEY_START) && !device->IsPressed(PADKEY_A) && !device->IsPressed(PADKEY_Y)) {
            gInput->AssignDevice(player, i);
            CWorld__InitControllers(gWorld);
            return 1;
        }
    }
    return 0;
}

// START was pressed. In a mini game for two players, the first to press it gets the pause menu.
extern "C" int MenuInput__StartPressed(int player) {
    if (MenuInput__IsEnabled()) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        if (device->IsPressed(PADKEY_START) && !device->IsPressed(PADKEY_A) && !device->IsPressed(PADKEY_Y)) {
            if (gWorld && (gLevels[gWorld->GetLevel()].flags & LEVEL_DINKY_GAME)) {
                if (gGame->twoPlayers && gGame->menuDevice == -1) gGame->menuDevice = player;
            }
            return 1;
        }
    }
    return 0;
}

// The select button was pressed. PauseMenu::unk_6CF34 makes it ignore one press.
extern "C" int MenuInput__Key14Pressed(int player) {
    if (MenuInput__IsEnabled()) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        if (device->IsPressed(kKeySelect)) {
            PauseMenu* menu = gWorld->hud;
            if (!menu->unk_6CF34) return 1;
            menu->unk_6CF34 = 0;
        }
    }
    return 0;
}
