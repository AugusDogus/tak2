// The pad of the avatar: calls the handlers of the state that runs.
#define OWNS_80115840
#include "game/functions.h"
#include "game/avatar.h"
#include "game/menu.h"
#include "game/world.h"

// The action of the ControllerMap that belongs to an input of AvatarInputMap.
struct AvatarButton {
    S32 action;
    S32 ignoreShift;                    // it counts with and without ACTION_SHIFT
};

// The handler of the stick takes its position.
struct StickHandler {
    virtual void Call(float x, float y);
};

extern "C" {
extern const AvatarButton lbl_8035FF84[19];
}

enum { PRESSED = 0, RELEASED = 1, HELD = 2 };

// AvatarInput::pad has the wrong type.
static inline ControllerMap* Pad(const AvatarInput* input) { return (ControllerMap*)(void*)input->pad; }

extern "C" {
// Constructor of AvatarInput.
AvatarInput* AvatarInput__ctor(AvatarInput* self)
{
    self->map = 0;
    self->pad = 0;
    self->enabled = 0;
    self->unk_C = 0;
    self->owned = 0;
    return self;
}

// Connects the pad of a player. Without one the input stays off.
void AvatarInput__Init(AvatarInput* self, InputDevice* pad, int enable, int owned)
{
    self->pad = pad;
    int enabled = 0;
    if (enable && pad) enabled = 1;
    self->enabled = enabled;
    self->unk_C = enabled;
    self->owned = owned;
}

// Calls the handlers for what happened to the buttons in this frame, then that of the stick. Nothing while a message box is open.
void AvatarInput__Update(AvatarInput* self)
{
    if (gWorld->hud->messageOpen != 0) return;
    if (self->map == 0) return;
    if (self->enabled != 0) {
        for (int i = 0; i < 19; i++) {
            if (self->map->handlers[i][PRESSED] != 0 && ControllerMap__IsPressed(Pad(self), lbl_8035FF84[i].action, lbl_8035FF84[i].ignoreShift) != 0)
                self->map->handlers[i][PRESSED]->Call();
            if (self->map->handlers[i][RELEASED] != 0 && ControllerMap__IsReleased(Pad(self), lbl_8035FF84[i].action, lbl_8035FF84[i].ignoreShift) != 0)
                self->map->handlers[i][RELEASED]->Call();
            if (self->map->handlers[i][HELD] != 0 &&
                ControllerMap__IsHeld((char*)Pad(self), lbl_8035FF84[i].action, lbl_8035FF84[i].ignoreShift) != 0)
                self->map->handlers[i][HELD]->Call();
        }
        StickHandler* stick = (StickHandler*)self->map->stick;
        if (stick != 0) {
            ControllerMap* pad = Pad(self);
            stick->Call(pad->stickX, pad->stickY);
        }
    } else {
        StickHandler* stick = (StickHandler*)self->map->stick;
        if (stick != 0) stick->Call(0.0f, 0.0f);
    }
}

// Calls the release handlers of the buttons that are held, for the moment when the player loses the control.
void AvatarInput__ReleaseAll(AvatarInput* self)
{
    if (!self->map) return;
    for (int i = 0; i < 19; i++) {
        if (self->map->handlers[i][RELEASED] && ControllerMap__IsHeld((char*)Pad(self), lbl_8035FF84[i].action, lbl_8035FF84[i].ignoreShift))
            self->map->handlers[i][RELEASED]->Call();
    }
}
}
