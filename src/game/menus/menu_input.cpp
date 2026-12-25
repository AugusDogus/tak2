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

int fn_8003D4A0(int player);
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
extern "C" int fn_8003CD38() { return lbl_80404E98; }

// Up was pressed in this frame.
extern "C" int fn_8003CD40(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyPressed(player, PADKEY_UP);
}

// Up is held.
extern "C" int fn_8003CDCC(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyDown(player, PADKEY_UP);
}

extern "C" int fn_8003CE3C(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyPressed(player, PADKEY_DOWN);
}

extern "C" int fn_8003CEC8(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyDown(player, PADKEY_DOWN);
}

extern "C" int fn_8003CF38(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyPressed(player, PADKEY_LEFT);
}

extern "C" int fn_8003CFC4(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyDown(player, PADKEY_LEFT);
}

extern "C" int fn_8003D034(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyPressed(player, PADKEY_RIGHT);
}

extern "C" int fn_8003D0C0(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyDown(player, PADKEY_RIGHT);
}

// A was pressed: choose the entry.
extern "C" int fn_8003D130(int player) {
    if (!fn_8003CD38()) return 0;
    return MenuKeyPressed(player, PADKEY_A);
}

// B was pressed, without A: go back. Needs a loaded level (the main menu is one too).
extern "C" int fn_8003D1BC(int player) {
    if (fn_8003CD38()) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        if (gWorld && device->IsPressed(PADKEY_B) && !device->IsPressed(PADKEY_A)) return 1;
    }
    return 0;
}

// B is held. Needs a loaded level (the main menu is one too).
extern "C" int fn_8003D274(int player) {
    if (fn_8003CD38()) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        if (gWorld && device->IsDown(PADKEY_B)) return 1;
    }
    return 0;
}

// START on the title screen. A player without a device gets the first free one on which START is pressed.
extern "C" int fn_8003D2E8(int player) {
    if (!fn_8003CD38()) return 0;
    if (gInput->HasDevice(player)) return fn_8003D4A0(player);
    for (unsigned i = 0; i < gInput->GetNumDevices(); i++) {
        if (gInput->IsDeviceAssigned(i)) continue;
        InputDevice* device = gInput->GetDevice(i);
        if (!device->IsConnected()) continue;
        if (device->IsPressed(PADKEY_START) && !device->IsPressed(PADKEY_A) && !device->IsPressed(PADKEY_Y)) {
            gInput->AssignDevice(player, i);
            fn_8006A5AC(gWorld);
            return 1;
        }
    }
    return 0;
}

// START was pressed. In a mini game for two players, the first to press it gets the pause menu.
extern "C" int fn_8003D4A0(int player) {
    if (fn_8003CD38()) {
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
extern "C" int fn_8003D5C8(int player) {
    if (fn_8003CD38()) {
        InputDevice* device = gInput->GetPlayerDevice(player);
        if (device->IsPressed(kKeySelect)) {
            PauseMenu* menu = gWorld->hud;
            if (!menu->unk_6CF34) return 1;
            menu->unk_6CF34 = 0;
        }
    }
    return 0;
}
