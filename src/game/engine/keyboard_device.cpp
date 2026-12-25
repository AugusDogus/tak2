// An input device that builds the state of a controller from single keys. The GameCube cannot read them: every key reads
// as released, and the game never creates such a device.
#define OWNS_801AADF0
#include "game/functions.h"

// Key codes of the controls. The order up, down, left, right of the sticks is taken from that of the direction buttons.
struct KeyboardLayout {
    S32 up;
    S32 down;
    S32 left;
    S32 right;
    S32 stickUp;          // 0x10
    S32 stickDown;
    S32 stickLeft;
    S32 stickRight;
    S32 key15;            // 0x20
    S32 cUp;
    S32 cDown;
    S32 cLeft;
    S32 cRight;           // 0x30
    S32 key16;
    S32 a;
    S32 x;
    S32 y;                // 0x40
    S32 b;
    S32 l;
    S32 r;
    S32 key11;            // 0x50
    S32 key12;
    S32 start;
    S32 key14;
};
SIZE_CHECK(KeyboardLayout, 0x60);

// Descriptive name: its GetName returns "Keyboard".
class KeyboardDevice : public InputDevice {
public:
    S32 unk_EC;
    KeyboardLayout layout;    // 0xF0

    virtual ~KeyboardDevice();                                                          // slot 0, 0x801AEDE8
    virtual const char* GetName();                                                      // slot 1, 0x801AEE1C
    virtual int SetResponse(int axis, int curve, float gain, float lead, float tail);   // slot 2, 0x801AC52C
    virtual int IsConnected();                                                          // slot 3, 0x801AC534
    virtual void BeginFrame();                                                          // slot 8, 0x801AC53C
    virtual void EndFrame();                                                            // slot 9, 0x801AC6B4
};
OFFSET_CHECK(KeyboardDevice, layout, 0xF0);

extern "C" {
void KeyboardDevice__ReadAxis(KeyboardDevice* self, F32* axis, int positiveKey, int negativeKey);
void KeyboardDevice__ReadKey(KeyboardDevice* self, int key, int code);
}

int KeyboardDevice::SetResponse(int axis, int curve, float gain, float lead, float tail) { return 1; }

int KeyboardDevice::IsConnected() { return 1; }

void KeyboardDevice::BeginFrame() {
    KeyboardLayout* k = &layout;
    KeyboardDevice__ReadAxis(this, &axes[PADAXIS_STICK_Y], k->stickUp, k->stickDown);
    KeyboardDevice__ReadAxis(this, &axes[PADAXIS_STICK_X], k->stickRight, k->stickLeft);
    KeyboardDevice__ReadAxis(this, &axes[PADAXIS_C_Y], k->cUp, k->cDown);
    KeyboardDevice__ReadAxis(this, &axes[PADAXIS_C_X], k->cRight, k->cLeft);
    KeyboardDevice__ReadKey(this, PADKEY_DOWN, k->down);
    KeyboardDevice__ReadKey(this, PADKEY_UP, k->up);
    KeyboardDevice__ReadKey(this, PADKEY_LEFT, k->left);
    KeyboardDevice__ReadKey(this, PADKEY_RIGHT, k->right);
    KeyboardDevice__ReadKey(this, PADKEY_B, k->b);
    KeyboardDevice__ReadKey(this, PADKEY_A, k->a);
    KeyboardDevice__ReadKey(this, PADKEY_X, k->x);
    KeyboardDevice__ReadKey(this, PADKEY_Y, k->y);
    KeyboardDevice__ReadKey(this, PADKEY_L, k->l);
    KeyboardDevice__ReadKey(this, PADKEY_R, k->r);
    KeyboardDevice__ReadKey(this, 11, k->key11);
    KeyboardDevice__ReadKey(this, 12, k->key12);
    KeyboardDevice__ReadKey(this, 15, k->key15);
    KeyboardDevice__ReadKey(this, 16, k->key16);
    KeyboardDevice__ReadKey(this, PADKEY_START, k->start);
    KeyboardDevice__ReadKey(this, 14, k->key14);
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
