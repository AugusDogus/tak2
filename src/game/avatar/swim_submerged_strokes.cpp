// Swimming under water, second part: the glide, the kick, the stroke and the dive, and the velocity that each of them wants.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/events.h"
#include "game/pickups.h"
#include "game/inline/avatar_helpers.h"


// Event at the end of a stroke: another one if the A button was pressed again in the last SwimStrokeWindow seconds (strokeWindow is
// what remains of them), a kick if it is only held (swimHeld), else a glide.
void AvatarSwimSubmerged::CompleteStroke(int thread)
{
    if (!swimHeld) {
        StartGlide();
    } else if (!(strokeWindow > 0.0f)) {
        StartKick();
    } else {
        CActor__SetAnimScriptVarInt(avatar, "swimCommand", SWIM_STROKE, thread);
        command = SWIM_STROKE;
    }
}

// Event in the middle of the dive: from here on it pushes the swimmer.
void AvatarSwimSubmerged::MidDive(int thread)
{
    divePush = 1.0f;
    mode->buoyancy = 1;    // SWIM_DIVING, see swim_mode.cpp
}

// Event at the end of the dive: the body is left with the pitch of the dive, then the same as after a stroke.
void AvatarSwimSubmerged::CompleteDive(int thread)
{
    mode->diveStarted = 0;
    AvatarModeSwim__SetPitch(mode, SwimDivePitch);
    if (!swimHeld) {
        StartGlide();
    } else if (!(strokeWindow > 0.0f)) {
        StartKick();
    } else {
        CActor__SetAnimScriptVarInt(avatar, "swimCommand", SWIM_STROKE, thread);
        command = SWIM_STROKE;
    }
}

// Starts to kick. Releasing the button ends it.
void AvatarSwimSubmerged::StartKick()
{
    int held = 1;
    command = SWIM_KICK;
    AvatarInputMap* inputs = &this->inputs;
    inputs->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onSwimPressed;
    inputs->handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = &onStartGlide;
    CActor__SetAnimScriptVarInt(avatar, "swimCommand", SWIM_KICK, 0);
    swimHeld = held;
}

// Starts to glide. Pressing the button starts a stroke.
void AvatarSwimSubmerged::StartGlide()
{
    int held = 0;
    command = SWIM_GLIDE;
    AvatarInputMap* inputs = &this->inputs;
    inputs->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onStartStroke;
    inputs->handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = &onSwimReleased;
    CActor__SetAnimScriptVarInt(avatar, "swimCommand", SWIM_GLIDE, 0);
    swimHeld = held;
}

static inline void SetForward(Vec3f& v, float speed)
{
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = speed;
}

// The wanted velocity in body space: forward for a kick and a stroke, along diveDirection for a dive, nothing before MidDive.
// oldStrokeWindow keeps the remaining stroke window for Step.
void AvatarSwimSubmerged::BeginStep()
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
void AvatarSwimSubmerged::TryPickUp()
{
    CAvatar* avatar = this->avatar;
    if (avatar->inventory->handItem) return;
    if (!CAvatar__FindTarget(avatar, kClass_Pickup, -1, &avatar->nearestPickup, 1.5f, Rad(90.0f), 0, 1.0f)) return;
    avatar = this->avatar;
    if (((CPickup*)(CActor*)avatar->nearestPickup)->info->flags & kPickupTakenByButton)
        AvatarInteractState__Start(&avatar->interactMode.state, AVATAR_INTERACT_PICK_UP);
}

// Debug display: a yellow cross at the position, half a unit to each side.
void AvatarSwimSubmerged::DebugDraw()
{
    const int yellow = 5;
    Vec3f* pos = avatar->GetPosition();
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
