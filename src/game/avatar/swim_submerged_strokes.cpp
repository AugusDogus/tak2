// Swimming under water, second part: the glide, the kick, the stroke and the dive, and the velocity that each of them wants.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/events.h"
#include "game/pickups.h"

// What the swimmer does, AvatarSwimSubmerged::command. The animation script gets it as "swimCommand", with SWIM_STROKE for a dive.
enum SwimCommand {
    SWIM_GLIDE = 0,         // the A button is up
    SWIM_KICK = 1,          // the A button is held
    SWIM_STROKE = 2,
    SWIM_DIVE = 3           // from the surface
};

// A row and the columns of AvatarInputMap::handlers.
enum { INPUT_A = 4 };
enum { INPUT_PRESSED = 0, INPUT_RELEASED = 1 };

enum { INTERACT_PICK_UP = 9 };                              // AvatarInteractState::step

extern "C" {
// Event at the end of a stroke: another one if the A button was pressed again in the last SwimStrokeWindow seconds (strokeWindow is
// what remains of them), a kick if it is only held (swimHeld), else a glide.
void CompleteStroke(AvatarSwimSubmerged* self, int thread)
{
    if (!self->swimHeld) {
        AvatarSwimSubmerged__StartGlide(self);
    } else if (!(self->strokeWindow > 0.0f)) {
        AvatarSwimSubmerged__StartKick(self);
    } else {
        CActor__SetAnimScriptVarInt(self->avatar, "swimCommand", SWIM_STROKE, thread);
        self->command = SWIM_STROKE;
    }
}

// Event in the middle of the dive: from here on it pushes the swimmer.
void MidDive(AvatarSwimSubmerged* self)
{
    self->divePush = 1.0f;
    self->mode->buoyancy = 1;    // SWIM_DIVING, see swim_mode.cpp
}

// Event at the end of the dive: the body is left with the pitch of the dive, then the same as after a stroke.
void CompleteDive(AvatarSwimSubmerged* self, int thread)
{
    self->mode->diveStarted = 0;
    AvatarModeSwim__SetPitch(self->mode, self->SwimDivePitch);
    if (!self->swimHeld) {
        AvatarSwimSubmerged__StartGlide(self);
    } else if (!(self->strokeWindow > 0.0f)) {
        AvatarSwimSubmerged__StartKick(self);
    } else {
        CActor__SetAnimScriptVarInt(self->avatar, "swimCommand", SWIM_STROKE, thread);
        self->command = SWIM_STROKE;
    }
}

// Starts to kick. Releasing the button ends it.
void AvatarSwimSubmerged__StartKick(AvatarSwimSubmerged* self)
{
    int held = 1;
    self->command = SWIM_KICK;
    AvatarInputMap* inputs = &self->inputs;
    inputs->handlers[INPUT_A][INPUT_PRESSED] = &self->on_104;
    inputs->handlers[INPUT_A][INPUT_RELEASED] = &self->on_154;
    CActor__SetAnimScriptVarInt(self->avatar, "swimCommand", SWIM_KICK, 0);
    self->swimHeld = held;
}

// Starts to glide. Pressing the button starts a stroke.
void AvatarSwimSubmerged__StartGlide(AvatarSwimSubmerged* self)
{
    int held = 0;
    self->command = SWIM_GLIDE;
    AvatarInputMap* inputs = &self->inputs;
    inputs->handlers[INPUT_A][INPUT_PRESSED] = &self->on_124;
    inputs->handlers[INPUT_A][INPUT_RELEASED] = &self->on_114;
    CActor__SetAnimScriptVarInt(self->avatar, "swimCommand", SWIM_GLIDE, 0);
    self->swimHeld = held;
}
}

static inline void SetForward(Vec3f& v, float speed)
{
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = speed;
}

// The wanted velocity in body space: forward for a kick and a stroke, along diveDirection for a dive, nothing before MidDive.
// oldStrokeWindow keeps the remaining stroke window for Step.
void AvatarSwimSubmerged::BeginStep(F32 dt)
{
    switch (command) {
    case SWIM_GLIDE:
        mode->velocity.Set(0.0f, 0.0f, 0.0f);
        break;
    case SWIM_KICK:
        SetForward(mode->velocity, kickAcceleration);
        break;
    case SWIM_STROKE:
        oldStrokeWindow = strokeWindow;
        SetForward(mode->velocity, strokeAcceleration);
        break;
    case SWIM_DIVE: {
        oldStrokeWindow = strokeWindow;
        Vec3f v = diveDirection * (diveAcceleration * divePush);
        mode->velocity = v;
        break;
    }
    }
    AvatarModeSwim__BeginStep(mode);
}

void AvatarSwimSubmerged::Step(F32 dt)
{
    if (command == SWIM_STROKE || command == SWIM_DIVE) strokeWindow = oldStrokeWindow - dt;
    AvatarModeSwim__Step(mode, dt);
}

// The B button: with empty hands, picks up an object in front of the swimmer, within 1.5 units and 90 degrees to each side.
extern "C" void AvatarSwimSubmerged__TryPickUp(AvatarSwimSubmerged* self)
{
    CAvatar* avatar = self->avatar;
    if (avatar->inventory->handItem) return;
    if (!CAvatar__FindTarget(avatar, kClass_Pickup, -1, &avatar->nearestPickup, 1.5f, Rad(90.0f), 0, 1.0f)) return;
    avatar = self->avatar;
    if (((CPickup*)(CActor*)avatar->nearestPickup)->info->flags & kPickupTakenByButton)
        AvatarInteractState__Start(&avatar->interactMode.state, INTERACT_PICK_UP);
}

// Debug display: a yellow cross at the position, half a unit to each side.
void AvatarSwimSubmerged::AvatarState_v27()
{
    const int yellow = 5;
    Vec3f* pos = avatar->Actor_v10();
    Vec3f a;
    Vec3f b;
    a.Set(pos->x + 0.5f, pos->y, pos->z);
    b.Set(pos->x - 0.5f, pos->y, pos->z);
    DebugDraw__Line_801BDA74(a, b, yellow);
    a.Set(pos->x, pos->y + 0.5f, pos->z);
    b.Set(pos->x, pos->y - 0.5f, pos->z);
    DebugDraw__Line_801BDA74(a, b, yellow);
    a.Set(pos->x, pos->y, pos->z + 0.5f);
    // The locals keep the order of the stores.
    float x = pos->x;
    float y = pos->y;
    b.Set(x, y, pos->z - 0.5f);
    DebugDraw__Line_801BDA74(a, b, yellow);
}
