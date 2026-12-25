#ifndef GAME_INLINE_KEYBOARD_DEVICE_H
#define GAME_INLINE_KEYBOARD_DEVICE_H
// The keyboard as an input device.
#include "game/engine.h"

// Key codes of the controls of a KeyboardDevice. The order up, down, left, right of the sticks is taken from that of the
// direction buttons.
struct KeyboardLayout {
    S32 up;
    S32 down;
    S32 left;
    S32 right;
    S32 stickUp;          // 0x10
    S32 stickDown;
    S32 stickLeft;
    S32 stickRight;
    S32 l3;               // 0x20
    S32 cUp;
    S32 cDown;
    S32 cLeft;
    S32 cRight;           // 0x30
    S32 r3;
    S32 a;
    S32 x;
    S32 y;                // 0x40
    S32 b;
    S32 l;
    S32 r;
    S32 l2;               // 0x50
    S32 r2;
    S32 start;
    S32 select;
};
SIZE_CHECK(KeyboardLayout, 0x60);

// Builds the state of a controller from single keys (descriptive name, its GetName returns "Keyboard"). The game never
// creates one, and the GameCube cannot read the keys.
class KeyboardDevice : public InputDevice {
public:
    S32 unk_EC;
    KeyboardLayout layout;    // 0xF0

    virtual ~KeyboardDevice() {}                                                        // slot 0, 0x801AEDE8
    virtual const char* GetName() { return "Keyboard"; }                                // slot 1, 0x801AEE1C
    virtual int SetResponse(int axis, int curve, float gain, float lead, float tail);   // slot 2, 0x801AC52C
    virtual int IsConnected();                                                          // slot 3, 0x801AC534
    virtual void BeginFrame();                                                          // slot 8, 0x801AC53C
    virtual void EndFrame();                                                            // slot 9, 0x801AC6B4
};
OFFSET_CHECK(KeyboardDevice, layout, 0xF0);

#endif
