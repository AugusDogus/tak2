// Base class of the input devices: state of the buttons and axes, and the response curves of the sticks.
#include "game/functions.h"

// Shape of a response curve, argument of InputDevice::SetResponse.
enum ResponseCurve {
    CURVE_LINEAR = 0,
    CURVE_SQUARE = 1,
    CURVE_EXPONENTIAL = 2,
    CURVE_POWER = 3       // the gain is the exponent
};

InputDevice::InputDevice() {
    F32* axis = axes;
    for (int i = 0; i < PADAXIS_COUNT; i++) *axis++ = 0.0f;
    axesOn = 1;
    stickIsDpad = 0;
    for (int i = 0; i < PADKEY_COUNT; i++) {
        keys[i].was = 0;
        keys[i].now = 0;
    }
    rumbleOn = 1;
}

static inline bool JustPressed(InputDevice* device, int key) {
    return device->keys[key].was == 0 && device->keys[key].now == 1;
}

// Despite its name: whether a button went down in this frame. Tests A twice and leaves out key 17.
extern "C" int InputDevice__IsAnyButtonPressed(InputDevice* self) {
    int any = 0;
    if (JustPressed(self, PADKEY_A)
        || JustPressed(self, PADKEY_B)
        || JustPressed(self, PADKEY_A)
        || JustPressed(self, PADKEY_X)
        || JustPressed(self, PADKEY_Y)
        || JustPressed(self, PADKEY_START)
        || JustPressed(self, PADKEY_SELECT)
        || JustPressed(self, PADKEY_R)
        || JustPressed(self, PADKEY_R2)
        || JustPressed(self, PADKEY_L)
        || JustPressed(self, PADKEY_L2)
        || JustPressed(self, PADKEY_LEFT)
        || JustPressed(self, PADKEY_DOWN)
        || JustPressed(self, PADKEY_RIGHT)
        || JustPressed(self, PADKEY_UP)
        || JustPressed(self, PADKEY_L3)
        || JustPressed(self, PADKEY_R3)
        || JustPressed(self, PADKEY_Z))
        any = 1;
    return any;
}

// Never true for a GameCube controller, which has no L2, R2 and SELECT.
int InputDevice::IsSoftResetComboHeld() {
    int held = 0;
    if (IsDown(PADKEY_L2) && IsDown(PADKEY_R2) && IsDown(PADKEY_START) && IsDown(PADKEY_SELECT)) held = 1;
    return held;
}

extern "C" {
// Makes the buttons that are down count as held, so that none of them is a new press.
void InputDevice__ClearPresses(InputDevice* self) {
    for (int i = 0; i < PADKEY_COUNT; i++) self->keys[i].was = self->keys[i].now;
}

// Whether a button is down or an axis is away from its centre.
int InputDevice__HasAnyInput(InputDevice* self) {
    for (int i = 0; i < PADKEY_COUNT; i++)
        if (self->keys[i].now) return 1;
    for (int i = 0; i < PADAXIS_COUNT; i++)
        if (Abs(self->axes[i]) > 0.001f) return 1;
    return 0;
}
}

void InputDevice::BeginFrame() {
    PadKey* key = keys;
    for (int i = 0; i < PADKEY_COUNT; i++) {
        key->was = key->now;
        key++;
    }
}

extern "C" {
// Lets the stick press the direction buttons as well, from half of its way on.
void InputDevice__DeriveStickDirections(InputDevice* self) {
    if (!self->stickIsDpad) return;
    const float limit = 0.5f;
    if (self->GetAxis(PADAXIS_STICK_X) < -limit) self->keys[PADKEY_LEFT].now = 1;
    if (self->GetAxis(PADAXIS_STICK_X) > limit) self->keys[PADKEY_RIGHT].now = 1;
    if (self->GetAxis(PADAXIS_STICK_Y) < -limit) self->keys[PADKEY_DOWN].now = 1;
    if (self->GetAxis(PADAXIS_STICK_Y) > limit) self->keys[PADKEY_UP].now = 1;
}

// Fills a table with the axis value (-1 to 1) of each of `count` stick positions, the centre in the middle. The first
// `lead` percent of the way from the centre give 0, the last `tail` percent give 1; between them the value follows the curve.
int InputDevice__BuildResponseCurve(InputDevice* self, F32* table, int count, int curve, float gain, float lead, float tail) {
    int half = (unsigned)count >> 1;
    float t = 0.0f;
    int first = (unsigned)((float)half * lead * 0.01f);
    int last = half - (unsigned)((float)half * tail * 0.01f);
    float step = 1.0f / (((float)half - 1.0f) * (100.0f - lead - tail) * 0.01f);
    if (gain == 0.0f) gain = 1.0f;
    for (int i = 0; i < half + 1; i++) {
        float value;
        if (i <= first) {
            value = 0.0f;
        } else if (i >= last && tail != 0.0f) {
            value = 1.0f;
        } else {
            switch (curve) {
            case CURVE_LINEAR: value = t * gain; break;
            case CURVE_SQUARE: value = t * t * gain; break;
            case CURVE_EXPONENTIAL: value = (expf(t) - 0.5f) / expf(1.0f) * gain; break;
            case CURVE_POWER: value = Abs(powf(t, gain)); break;
            }
            t += step;
        }
        if (value > 1.0f) value = 1.0f;
        else if (value < 0.0f) value = 0.0f;
        if (half - i >= 0) table[half - i] = -value;
        if (half + i < count) table[half + i] = value;
    }
    return 1;
}
}
