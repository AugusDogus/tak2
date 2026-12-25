// ControllerMap: the actions of a player, mapped to the buttons of an input device, and the filtered stick.
#define OWNS_80052EAC
#include "game/functions.h"
#include "game/engine.h"

extern "C" {
void ControllerMap__Reset(ControllerMap* self);
void ControllerMap__Update(ControllerMap* self);
void ControllerMap__SetAxisX(ControllerMap* self, int axis);
void ControllerMap__SetAxisY(ControllerMap* self, int axis);
void ControllerMap__SetAxisZ(ControllerMap* self, int axis);
void ControllerMap__MapAction(ControllerMap* self, int action, int key, int needsShift);
void ControllerMap__SetDefaults(ControllerMap* self, int);
void StickFilter__Reset(F32* filter);
void StickFilter__Push(F32* history, float v);
void ControllerMap__ClearShiftAtPress(ControllerMap* self);
float StickFilter__Step(F32* filter, float v);
}

enum { kNumMaps = 4 };

static inline int IsReleased(InputDevice* device, int key)
{
    int off = 0;
    if (device->keys[key].was == 1) off = device->keys[key].now == 0;
    return off;
}

extern "C" {
ControllerMap* ControllerMap__Get(int player) { return &lbl_80404EF0[player]; }

// Constructor.
ControllerMap* ControllerMap__ctor(ControllerMap* self)
{
    self->device = 0;
    self->stickLength = 0.0f;
    self->stickY = 0.0f;
    self->stickX = 0.0f;
    self->stickOnly = 0;
    ControllerMap__SetDefaults(self, 0);
    StickFilter__Reset(self->filterX);
    StickFilter__Reset(self->filterY);
    StickFilter__Reset(self->filterZ);
    ControllerMap__ClearShiftAtPress(self);
    return self;
}

void ControllerMap__SetDevice(ControllerMap* self, InputDevice* device) { self->device = device; }

void ControllerMap__ResetAll()
{
    for (unsigned int i = 0; i < kNumMaps; i++) ControllerMap__Reset(&lbl_80404EF0[i]);
}

// Clears the filters and the remembered shift key.
void ControllerMap__Reset(ControllerMap* self)
{
    StickFilter__Reset(self->filterX);
    StickFilter__Reset(self->filterY);
    StickFilter__Reset(self->filterZ);
    ControllerMap__ClearShiftAtPress(self);
}

void ControllerMap__UpdateAll()
{
    for (unsigned int i = 0; i < kNumMaps; i++) ControllerMap__Update(&lbl_80404EF0[i]);
}

// Reads the stick for this frame. While it is centred the direction buttons move it, smoothed by the filters.
// Also remembers for each key that goes down whether the shift key was held.
void ControllerMap__Update(ControllerMap* self)
{
    if (!self->device) return;
    self->stickX = self->device->GetAxis(self->axisX);
    if (self->stickX != 0.0f) {
        StickFilter__Reset(self->filterX);
    } else if (!self->stickOnly) {
        InputDevice* device = self->device;
        float d;
        if (device->IsDown(PADKEY_LEFT) == device->IsDown(PADKEY_RIGHT)) d = 0.0f;
        else if (device->IsDown(PADKEY_LEFT) && self->stickX > -0.1f) d = -1.0f;
        else if (self->stickX < 0.1f) d = 1.0f;
        self->stickX = StickFilter__Step(self->filterX, d);
    }
    self->stickY = self->device->GetAxis(self->axisY);
    if (self->stickY != 0.0f) {
        StickFilter__Reset(self->filterY);
    } else if (!self->stickOnly) {
        InputDevice* device = self->device;
        float d;
        if (device->IsDown(PADKEY_UP) == device->IsDown(PADKEY_DOWN)) d = 0.0f;
        else if (device->IsDown(PADKEY_DOWN) && self->stickY > -0.1f) d = -1.0f;
        else if (self->stickY < 0.1f) d = 1.0f;
        self->stickY = StickFilter__Step(self->filterY, d);
    }
    float z = self->device->GetAxis(self->axisZ);
    StickFilter__Push(self->axisHistory, z);
    if (!self->stickOnly) {
        float a = self->device->IsDown(PADKEY_A) ? 1.0f : 0.0f;
        StickFilter__Push(self->filterZ, a);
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
int ControllerMap__IsPressed(ControllerMap* self, int action, int raw)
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

int ControllerMap__IsReleased(ControllerMap* self, int action, int raw)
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

int ControllerMap__IsHeld(ControllerMap* self, int action, int raw)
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

void ControllerMap__SetAxisX(ControllerMap* self, int axis) { self->axisX = axis; }

void ControllerMap__SetAxisY(ControllerMap* self, int axis) { self->axisY = axis; }

void ControllerMap__SetAxisZ(ControllerMap* self, int axis) { self->axisZ = axis; }

// Maps an action to a key. The shift action itself cannot need the shift key.
void ControllerMap__MapAction(ControllerMap* self, int action, int key, int needsShift)
{
    if (action == ACTION_SHIFT && needsShift) return;
    self->keys[action] = key;
    self->needsShift[action] = needsShift;
}

// The default mapping.
void ControllerMap__SetDefaults(ControllerMap* self, int)
{
    ControllerMap__SetAxisX(self, PADAXIS_STICK_X);
    ControllerMap__SetAxisY(self, PADAXIS_STICK_Y);
    ControllerMap__SetAxisZ(self, 11);
    ControllerMap__MapAction(self, 0, PADKEY_A, 0);
    ControllerMap__MapAction(self, 1, PADKEY_B, 0);
    ControllerMap__MapAction(self, 2, PADKEY_Y, 0);
    ControllerMap__MapAction(self, 3, PADKEY_X, 0);
    ControllerMap__MapAction(self, ACTION_SHIFT, PADKEY_L, 0);
    ControllerMap__MapAction(self, 9, PADKEY_A, 1);
    ControllerMap__MapAction(self, 10, PADKEY_B, 1);
    ControllerMap__MapAction(self, 11, PADKEY_Y, 1);
    ControllerMap__MapAction(self, 12, PADKEY_X, 1);
    ControllerMap__MapAction(self, 5, PADKEY_R, 0);
    ControllerMap__MapAction(self, 14, PADKEY_R, 1);
    ControllerMap__MapAction(self, 6, PADKEY_Z, 0);
    ControllerMap__MapAction(self, 15, PADKEY_Z, 1);
    ControllerMap__MapAction(self, 4, 12, 0);
    ControllerMap__MapAction(self, 13, 12, 1);
    ControllerMap__MapAction(self, 18, 16, 0);
    ControllerMap__MapAction(self, 23, PADKEY_Z, 0);
    ControllerMap__MapAction(self, 24, PADKEY_L, 0);
    ControllerMap__MapAction(self, 25, PADKEY_R, 0);
    ControllerMap__MapAction(self, 22, PADKEY_LEFT, 0);
    ControllerMap__MapAction(self, 20, PADKEY_RIGHT, 0);
    ControllerMap__MapAction(self, 19, PADKEY_UP, 0);
    ControllerMap__MapAction(self, 21, PADKEY_DOWN, 0);
}

void StickFilter__Reset(F32* filter)
{
    for (int i = 0; i < 3; i++) *filter++ = 0.0f;
}

// Puts a value in front of the last two.
void StickFilter__Push(F32* history, float v)
{
    history[2] = history[1];
    history[1] = history[0];
    history[0] = v;
}

void ControllerMap__ClearShiftAtPress(ControllerMap* self)
{
    for (int i = 0; i < PADKEY_COUNT; i++) self->shiftAtPress[i] = 0;
}

// Smooths v with a filter of second order over the last three results.
float StickFilter__Step(F32* filter, float v)
{
    float r = v * 0.125f + (filter[2] * 0.125f + (filter[0] * 1.5f - filter[1] * 0.75f));
    filter[2] = filter[1];
    filter[1] = filter[0];
    filter[0] = r;
    return r;
}
}
