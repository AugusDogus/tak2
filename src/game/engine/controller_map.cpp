// ControllerMap: the actions of a player, mapped to the buttons of an input device, and the filtered stick.
#define OWNS_80052EAC
#include "game/functions.h"
#include "game/engine.h"

extern "C" {
void fn_8005403C(ControllerMap* self);
void fn_800540CC(ControllerMap* self);
void fn_800546E0(ControllerMap* self, int axis);
void fn_800546E8(ControllerMap* self, int axis);
void fn_800546F0(ControllerMap* self, int axis);
void fn_800546F8(ControllerMap* self, int action, int key, int needsShift);
void fn_80054720(ControllerMap* self, int);
void fn_80054934(F32* filter);
void fn_80054954(F32* history, float v);
void fn_8005496C(ControllerMap* self);
float fn_8005498C(F32* filter, float v);
}

enum { kNumMaps = 4 };

static inline int IsReleased(InputDevice* device, int key)
{
    int off = 0;
    if (device->keys[key].was == 1) off = device->keys[key].now == 0;
    return off;
}

extern "C" {
ControllerMap* fn_80053F68(int player) { return &lbl_80404EF0[player]; }

// Constructor.
ControllerMap* fn_80053F78(ControllerMap* self)
{
    self->device = 0;
    self->stickLength = 0.0f;
    self->stickY = 0.0f;
    self->stickX = 0.0f;
    self->stickOnly = 0;
    fn_80054720(self, 0);
    fn_80054934(self->filterX);
    fn_80054934(self->filterY);
    fn_80054934(self->filterZ);
    fn_8005496C(self);
    return self;
}

void fn_80053FEC(ControllerMap* self, InputDevice* device) { self->device = device; }

void fn_80053FF4()
{
    for (unsigned int i = 0; i < kNumMaps; i++) fn_8005403C(&lbl_80404EF0[i]);
}

// Clears the filters and the remembered shift key.
void fn_8005403C(ControllerMap* self)
{
    fn_80054934(self->filterX);
    fn_80054934(self->filterY);
    fn_80054934(self->filterZ);
    fn_8005496C(self);
}

void fn_80054084()
{
    for (unsigned int i = 0; i < kNumMaps; i++) fn_800540CC(&lbl_80404EF0[i]);
}

// Reads the stick for this frame. While it is centred the direction buttons move it, smoothed by the filters.
// Also remembers for each key that goes down whether the shift key was held.
void fn_800540CC(ControllerMap* self)
{
    if (!self->device) return;
    self->stickX = self->device->GetAxis(self->axisX);
    if (self->stickX != 0.0f) {
        fn_80054934(self->filterX);
    } else if (!self->stickOnly) {
        InputDevice* device = self->device;
        float d;
        if (device->IsDown(PADKEY_LEFT) == device->IsDown(PADKEY_RIGHT)) d = 0.0f;
        else if (device->IsDown(PADKEY_LEFT) && self->stickX > -0.1f) d = -1.0f;
        else if (self->stickX < 0.1f) d = 1.0f;
        self->stickX = fn_8005498C(self->filterX, d);
    }
    self->stickY = self->device->GetAxis(self->axisY);
    if (self->stickY != 0.0f) {
        fn_80054934(self->filterY);
    } else if (!self->stickOnly) {
        InputDevice* device = self->device;
        float d;
        if (device->IsDown(PADKEY_UP) == device->IsDown(PADKEY_DOWN)) d = 0.0f;
        else if (device->IsDown(PADKEY_DOWN) && self->stickY > -0.1f) d = -1.0f;
        else if (self->stickY < 0.1f) d = 1.0f;
        self->stickY = fn_8005498C(self->filterY, d);
    }
    float z = self->device->GetAxis(self->axisZ);
    fn_80054954(self->axisHistory, z);
    if (!self->stickOnly) {
        float a = self->device->IsDown(PADKEY_A) ? 1.0f : 0.0f;
        fn_80054954(self->filterZ, a);
    }
    self->stickLength = Vec3f(self->stickX, self->stickY, 0.0f).Length();
    if (self->stickLength > 1.0f) self->stickLength = 1.0f;
    int shift = self->device->IsDown(self->keys[ACTION_SHIFT]);
    for (int i = 1; i < PADKEY_COUNT; i++) {
        if (self->device->IsPressed(i)) self->shiftAtPress[i] = shift;
    }
}

// The next three tell whether an action started, ended or goes on in this frame. An action that needs the shift key counts only
// if that was held when its key went down, any other action only if it was not. `raw` looks at the key alone.
int fn_800543DC(ControllerMap* self, int action, int raw)
{
    InputDevice* device = self->device;
    if (!device) return 0;
    if (raw) return device->IsPressed(self->keys[action]);
    if (self->needsShift[action]) {
        int key = self->keys[action];
        int result = 0;
        if (device->IsPressed(key) && self->shiftAtPress[key]) result = 1;
        return result;
    } else {
        int key = self->keys[action];
        int result = 0;
        if (device->IsPressed(key) && !self->shiftAtPress[key]) result = 1;
        return result;
    }
}

int fn_80054500(ControllerMap* self, int action, int raw)
{
    InputDevice* device = self->device;
    if (!device) return 0;
    if (raw) return IsReleased(device, self->keys[action]);
    if (self->needsShift[action]) {
        int key = self->keys[action];
        int result = 0;
        if (IsReleased(device, key) && self->shiftAtPress[key]) result = 1;
        return result;
    } else {
        int key = self->keys[action];
        int result = 0;
        if (IsReleased(device, key) && !self->shiftAtPress[key]) result = 1;
        return result;
    }
}

int fn_80054618(ControllerMap* self, int action, int raw)
{
    if (!self->device) return 0;
    if (raw) return self->device->IsDown(self->GetKey(action));
    if (self->needsShift[action]) {
        int key = self->keys[action];
        int result = 0;
        if (self->device->IsDown(key) && self->shiftAtPress[key]) result = 1;
        return result;
    } else {
        int key = self->keys[action];
        int result = 0;
        if (self->device->IsDown(key)) result = self->shiftAtPress[key] == 0;
        return result;
    }
}

void fn_800546E0(ControllerMap* self, int axis) { self->axisX = axis; }

void fn_800546E8(ControllerMap* self, int axis) { self->axisY = axis; }

void fn_800546F0(ControllerMap* self, int axis) { self->axisZ = axis; }

// Maps an action to a key. The shift action itself cannot need the shift key.
void fn_800546F8(ControllerMap* self, int action, int key, int needsShift)
{
    if (action == ACTION_SHIFT && needsShift) return;
    self->keys[action] = key;
    self->needsShift[action] = needsShift;
}

// The default mapping.
void fn_80054720(ControllerMap* self, int)
{
    fn_800546E0(self, PADAXIS_STICK_X);
    fn_800546E8(self, PADAXIS_STICK_Y);
    fn_800546F0(self, 11);
    fn_800546F8(self, 0, PADKEY_A, 0);
    fn_800546F8(self, 1, PADKEY_B, 0);
    fn_800546F8(self, 2, PADKEY_Y, 0);
    fn_800546F8(self, 3, PADKEY_X, 0);
    fn_800546F8(self, ACTION_SHIFT, PADKEY_L, 0);
    fn_800546F8(self, 9, PADKEY_A, 1);
    fn_800546F8(self, 10, PADKEY_B, 1);
    fn_800546F8(self, 11, PADKEY_Y, 1);
    fn_800546F8(self, 12, PADKEY_X, 1);
    fn_800546F8(self, 5, PADKEY_R, 0);
    fn_800546F8(self, 14, PADKEY_R, 1);
    fn_800546F8(self, 6, PADKEY_Z, 0);
    fn_800546F8(self, 15, PADKEY_Z, 1);
    fn_800546F8(self, 4, 12, 0);
    fn_800546F8(self, 13, 12, 1);
    fn_800546F8(self, 18, 16, 0);
    fn_800546F8(self, 23, PADKEY_Z, 0);
    fn_800546F8(self, 24, PADKEY_L, 0);
    fn_800546F8(self, 25, PADKEY_R, 0);
    fn_800546F8(self, 22, PADKEY_LEFT, 0);
    fn_800546F8(self, 20, PADKEY_RIGHT, 0);
    fn_800546F8(self, 19, PADKEY_UP, 0);
    fn_800546F8(self, 21, PADKEY_DOWN, 0);
}

void fn_80054934(F32* filter)
{
    for (int i = 0; i < 3; i++) *filter++ = 0.0f;
}

// Puts a value in front of the last two.
void fn_80054954(F32* history, float v)
{
    history[2] = history[1];
    history[1] = history[0];
    history[0] = v;
}

void fn_8005496C(ControllerMap* self)
{
    for (int i = 0; i < PADKEY_COUNT; i++) self->shiftAtPress[i] = 0;
}

// Smooths v with a filter of second order over the last three results.
float fn_8005498C(F32* filter, float v)
{
    float r = v * 0.125f + (filter[2] * 0.125f + (filter[0] * 1.5f - filter[1] * 0.75f));
    filter[2] = filter[1];
    filter[1] = filter[0];
    filter[0] = r;
    return r;
}
}
