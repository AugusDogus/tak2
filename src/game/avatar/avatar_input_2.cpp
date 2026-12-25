// The pad of the avatar: buttons, sticks and the stick as an angle and a length.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/inline/avatar_helpers.h"

extern "C" {
// Is the button of an input held?
int AvatarInput__IsHeld(AvatarInput* self, int input)
{
    int held;
    if (!self->enabled) held = 0;
    else held = ControllerMap__IsHeld(Pad(self), kAvatarButtons[input].action, kAvatarButtons[input].ignoreShift);
    return held;
}

// Was it pressed in this frame?
int AvatarInput__IsPressed(AvatarInput* self, int input)
{
    int pressed;
    if (!self->enabled) pressed = 0;
    else pressed = ControllerMap__IsPressed(Pad(self), kAvatarButtons[input].action, kAvatarButtons[input].ignoreShift);
    return pressed;
}

// Is the shift button held?
int AvatarInput__IsShiftHeld(AvatarInput* self)
{
    if (self->enabled) return ControllerMap__IsHeld(Pad(self), ACTION_SHIFT, 1);
    return 0;
}

// Was it released in this frame?
int AvatarInput__IsReleased(AvatarInput* self, int input)
{
    int released;
    if (!self->enabled) released = 0;
    else released = ControllerMap__IsReleased(Pad(self), kAvatarButtons[input].action, kAvatarButtons[input].ignoreShift);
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

// Position of the C stick. It is not switched off by `enabled` but by `cameraEnabled`.
void AvatarInput__GetCStick(AvatarInput* self, F32* x, F32* y)
{
    if (self->cameraEnabled) {
        InputDevice* device = Pad(self)->device;
        *x = device->GetAxis(PADAXIS_C_X);
        *y = device->GetAxis(PADAXIS_C_Y);
    } else {
        *x = 0.0f;
        *y = 0.0f;
    }
}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constant. The code is a guess.
float AvatarInput__Dropped(AvatarInput* self)
{
    if (self->enabled) return Avatar__GetInputLength(Pad(self)->stickX, Pad(self)->stickY);
    return 0.0f;
}
#endif

int Avatar__AreInputAxesNearZero(float x, float y) { return __builtin_fabsf(x) < 0.0001f && __builtin_fabsf(y) < 0.0001f; }

// Direction of the stick, 0 for forward and positive to the left.
float Avatar__GetInputAngleRadians(float x, float y)
{
    float left = -x;
    float angle;
    if (y == 0.0f) {
        if (left == 0.0f) angle = 0.0f;
        else if (left > 0.0f) angle = kPI * 0.5f;
        else angle = -kPI * 0.5f;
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
