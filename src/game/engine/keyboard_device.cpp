// An input device that builds the state of a controller from single keys. The GameCube cannot read them: every key reads
// as released, and the game never creates such a device.
#include "game/functions.h"
#include "game/inline/keyboard_device.h"

// Retail has only the strings and the table of the next two functions, which read the keys of the layout from their names.
// Their code is a guess.
extern "C" {
int KeyboardLayout__Dropped2(const char* key);

void KeyboardLayout__Dropped1(KeyboardLayout* self, const char* (*getKey)(const char* control)) {
    self->up = KeyboardLayout__Dropped2(getKey("DPAD_UP"));
    self->down = KeyboardLayout__Dropped2(getKey("DPAD_DOWN"));
    self->left = KeyboardLayout__Dropped2(getKey("DPAD_LEFT"));
    self->right = KeyboardLayout__Dropped2(getKey("DPAD_RIGHT"));
    self->stickUp = KeyboardLayout__Dropped2(getKey("STICK1_UP"));
    self->stickDown = KeyboardLayout__Dropped2(getKey("STICK1_DOWN"));
    self->stickLeft = KeyboardLayout__Dropped2(getKey("STICK1_LEFT"));
    self->stickRight = KeyboardLayout__Dropped2(getKey("STICK1_RIGHT"));
    self->l3 = KeyboardLayout__Dropped2(getKey("BUTTON_STICK1"));
    self->cUp = KeyboardLayout__Dropped2(getKey("STICK2_UP"));
    self->cDown = KeyboardLayout__Dropped2(getKey("STICK2_DOWN"));
    self->cLeft = KeyboardLayout__Dropped2(getKey("STICK2_LEFT"));
    self->cRight = KeyboardLayout__Dropped2(getKey("STICK2_RIGHT"));
    self->r3 = KeyboardLayout__Dropped2(getKey("BUTTON_STICK2"));
    self->a = KeyboardLayout__Dropped2(getKey("BUTTON_X"));
    self->b = KeyboardLayout__Dropped2(getKey("BUTTON_O"));
    self->y = KeyboardLayout__Dropped2(getKey("BUTTON_TRI"));
    self->x = KeyboardLayout__Dropped2(getKey("BUTTON_SQUARE"));
    self->l = KeyboardLayout__Dropped2(getKey("BUTTON_L1"));
    self->r = KeyboardLayout__Dropped2(getKey("BUTTON_R1"));
    self->l2 = KeyboardLayout__Dropped2(getKey("BUTTON_L2"));
    self->r2 = KeyboardLayout__Dropped2(getKey("BUTTON_R2"));
    self->start = KeyboardLayout__Dropped2(getKey("BUTTON_START"));
    self->select = KeyboardLayout__Dropped2(getKey("BUTTON_SELECT"));
}

// The code of a key, -1 for a wrong name.
int KeyboardLayout__Dropped2(const char* key) {
    struct KeyName { const char* name; S32 code; };
    static const KeyName kKeyNames[] = {
        { "A", 0 }, { "B", 1 }, { "C", 2 }, { "D", 3 }, { "E", 4 }, { "F", 5 }, { "G", 6 }, { "H", 7 }, { "I", 8 },
        { "J", 9 }, { "K", 10 }, { "L", 11 }, { "M", 12 }, { "N", 13 }, { "O", 14 }, { "P", 15 }, { "Q", 16 },
        { "R", 17 }, { "S", 18 }, { "T", 19 }, { "U", 20 }, { "V", 21 }, { "W", 22 }, { "X", 23 }, { "Y", 24 },
        { "Z", 25 }, { "0", 26 }, { "1", 27 }, { "2", 28 }, { "3", 29 }, { "4", 30 }, { "5", 31 }, { "6", 32 },
        { "7", 33 }, { "8", 34 }, { "9", 35 }, { "SPACE", 36 }, { "TILDE", 37 }, { "MINUS", 38 }, { "PLUS", 39 },
        { "LEFTBRACKET", 40 }, { "RIGHTBRACKET", 41 }, { "FORWARDSLASH", 42 }, { "SEMICOLON", 43 },
        { "QUOTE", 44 }, { "PERIOD", 45 }, { "COMMA", 46 }, { "BACKSLASH", 47 }, { "ESCAPE", 48 },
        { "BACKSPACE", 49 }, { "TAB", 50 }, { "ENTER", 51 }, { "INSERT", 52 }, { "DELETE", 53 }, { "HOME", 54 },
        { "END", 55 }, { "PAGEUP", 56 }, { "PAGEDOWN", 57 }, { "UP", 58 }, { "DOWN", 59 }, { "LEFT", 60 },
        { "CENTER", 61 }, { "RIGHT", 62 }, { "MULTIPLY", 63 }, { "ADD", 64 }, { "SUBTRACT", 65 }, { "DIVIDE", 66 },
        { "F1", 67 }, { "F2", 68 }, { "F3", 69 }, { "F4", 70 }, { "F5", 71 }, { "F6", 72 }, { "F7", 73 },
        { "F8", 74 }, { "F9", 75 }, { "MOUSELEFT", 76 }, { "MOUSEMIDDLE", 77 }, { "MOUSERIGHT", 78 },
        { "MOUSEWHEELUP", 79 }, { "MOUSEWHEELDOWN", 80 }, { "SHIFT", 81 }, { "CONTROL", 82 },
    };
    for (unsigned i = 0; i < sizeof(kKeyNames) / sizeof(kKeyNames[0]); i++) {
        if (strcmp(kKeyNames[i].name, key) == 0) return kKeyNames[i].code;
    }
    return -1;
}
}

int KeyboardDevice::SetResponse(int axis, int curve, float gain, float lead, float tail) { return 1; }

int KeyboardDevice::IsConnected() { return 1; }

void KeyboardDevice::BeginFrame() {
    KeyboardLayout* codes = &layout;
    KeyboardDevice__ReadAxis(this, &axes[PADAXIS_STICK_Y], codes->stickUp, codes->stickDown);
    KeyboardDevice__ReadAxis(this, &axes[PADAXIS_STICK_X], codes->stickRight, codes->stickLeft);
    KeyboardDevice__ReadAxis(this, &axes[PADAXIS_C_Y], codes->cUp, codes->cDown);
    KeyboardDevice__ReadAxis(this, &axes[PADAXIS_C_X], codes->cRight, codes->cLeft);
    KeyboardDevice__ReadKey(this, PADKEY_DOWN, codes->down);
    KeyboardDevice__ReadKey(this, PADKEY_UP, codes->up);
    KeyboardDevice__ReadKey(this, PADKEY_LEFT, codes->left);
    KeyboardDevice__ReadKey(this, PADKEY_RIGHT, codes->right);
    KeyboardDevice__ReadKey(this, PADKEY_B, codes->b);
    KeyboardDevice__ReadKey(this, PADKEY_A, codes->a);
    KeyboardDevice__ReadKey(this, PADKEY_X, codes->x);
    KeyboardDevice__ReadKey(this, PADKEY_Y, codes->y);
    KeyboardDevice__ReadKey(this, PADKEY_L, codes->l);
    KeyboardDevice__ReadKey(this, PADKEY_R, codes->r);
    KeyboardDevice__ReadKey(this, PADKEY_L2, codes->l2);
    KeyboardDevice__ReadKey(this, PADKEY_R2, codes->r2);
    KeyboardDevice__ReadKey(this, PADKEY_L3, codes->l3);
    KeyboardDevice__ReadKey(this, PADKEY_R3, codes->r3);
    KeyboardDevice__ReadKey(this, PADKEY_START, codes->start);
    KeyboardDevice__ReadKey(this, PADKEY_SELECT, codes->select);
}

void KeyboardDevice::EndFrame() {}

extern "C" {
// Sets an axis from a pair of keys: always centred here.
void KeyboardDevice__ReadAxis(KeyboardDevice* self, F32* axis, int positiveKey, int negativeKey) { *axis = 0.0f; }

// Sets a button from a key: always released here.
void KeyboardDevice__ReadKey(KeyboardDevice* self, int key, int code) {
    self->keys[key].was = self->keys[key].now;
    self->keys[key].now = 0;
}
}
