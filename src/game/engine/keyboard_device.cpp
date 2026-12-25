// An input device that builds the state of a controller from single keys. The GameCube cannot read them: every key reads
// as released, and the game never creates such a device.
#include "game/functions.h"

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
