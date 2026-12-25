// The pad of the avatar: buttons, sticks and the stick as an angle and a length.
#define OWNS_80119BE8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"

// Action of a player for an input of AvatarInputMap.
struct InputAction {
    S32 action;                         // number in ControllerMap
    S32 raw;                            // ignore the shift action
};

extern "C" {
extern const InputAction lbl_8035FF84[19];
}

static inline ControllerMap* Pad(const AvatarInput* input) { return (ControllerMap*)input->pad; }

extern "C" {
// Is the button of an input held?
int AvatarInput__IsHeld(AvatarInput* self, int input)
{
    int held;
    if (!self->enabled) held = 0;
    else held = ControllerMap__IsHeld((char*)Pad(self), lbl_8035FF84[input].action, lbl_8035FF84[input].raw);
    return held;
}

// Was it pressed in this frame?
int AvatarInput__IsPressed(AvatarInput* self, int input)
{
    int pressed;
    if (!self->enabled) pressed = 0;
    else pressed = ControllerMap__IsPressed(Pad(self), lbl_8035FF84[input].action, lbl_8035FF84[input].raw);
    return pressed;
}

// Is the shift button held?
int AvatarInput__IsShiftHeld(AvatarInput* self)
{
    if (self->enabled) return ControllerMap__IsHeld((char*)Pad(self), ACTION_SHIFT, 1);
    return 0;
}

// Was it released in this frame?
int AvatarInput__IsReleased(AvatarInput* self, int input)
{
    int released;
    if (!self->enabled) released = 0;
    else released = ControllerMap__IsReleased(Pad(self), lbl_8035FF84[input].action, lbl_8035FF84[input].raw);
    return released;
}

// Position of the main stick.
void AvatarInput__GetStick(AvatarInput* self, F32* x, F32* y)
{
    if (self->enabled) {
        *x = Pad(self)->stickX;
        *y = Pad(self)->stickY;
    } else {
        *x = 0.0f;
        *y = 0.0f;
    }
}

// Position of the C stick. It is not switched off by `enabled` but by the word after it.
void AvatarInput__GetCStick(AvatarInput* self, F32* x, F32* y)
{
    if (self->unk_C) {
        InputDevice* device = Pad(self)->device;
        *x = device->GetAxis(PADAXIS_C_X);
        *y = device->GetAxis(PADAXIS_C_Y);
    } else {
        *x = 0.0f;
        *y = 0.0f;
    }
}

int Avatar__AreInputAxesNearZero(float x, float y) { return __builtin_fabsf(x) < 0.0001f && __builtin_fabsf(y) < 0.0001f; }

// Direction of the stick, 0 for forward and positive to the left.
float Avatar__GetInputAngleRadians(float x, float y)
{
    float left = -x;
    float angle;
    if (y == 0.0f) {
        if (left == 0.0f) angle = 0.0f;
        else if (left > 0.0f) angle = lbl_80406F68 * 0.5f;
        else angle = -lbl_80406F68 * 0.5f;
    } else {
        angle = atan2f(left, y);
    }
    return angle;
}

// How far the stick is pushed, at most 1.
float Avatar__GetInputLength(float x, float y)
{
    float length = sqrtf(x * x + y * y);
    if (length > 1.0f) length = 1.0f;
    return length;
}
}

AvatarInputMap::AvatarInputMap()
{
    for (int i = 0; i < 19; i++) {
        for (int k = 2; k >= 0; k--) handlers[i][k] = 0;
    }
    stick = 0;
}
