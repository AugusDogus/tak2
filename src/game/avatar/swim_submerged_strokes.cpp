// Swimming under water, second part: the glide, the kick, the stroke and the dive, and the velocity that each of them wants.
#define OWNS_80123F04
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/events.h"
#include "game/pickups.h"

// What the swimmer does, AvatarSwimSubmerged::unk_1A4. The animation script gets it as "swimCommand", with SWIM_STROKE for a dive.
enum SwimCommand {
    SWIM_GLIDE = 0,         // the button is up
    SWIM_KICK = 1,          // the button is held
    SWIM_STROKE = 2,
    SWIM_DIVE = 3           // from the surface
};

enum { INPUT_SWIM = 4 };                                    // the button, a row of AvatarInputMap::handlers
enum { INPUT_PRESSED = 0, INPUT_RELEASED = 1 };
enum { INTERACT_PICK_UP = 9 };                              // AvatarInteractState::step
enum { PICKUP_BY_BUTTON = 0x1 };                            // PickupType::flags: taken with the button, not by touch

extern "C" {
void AvatarSwimSubmerged__StartKick(AvatarSwimSubmerged* self);
void AvatarSwimSubmerged__StartGlide(AvatarSwimSubmerged* self);

// Event at the end of a stroke: another one if the button was pressed again in the last SwimStrokeWindow seconds (unk_1AC is
// what remains of them), a kick if it is only held (unk_1A8), else a glide.
void CompleteStroke(AvatarSwimSubmerged* self, int thread)
{
    if (!self->unk_1A8) {
        AvatarSwimSubmerged__StartGlide(self);
    } else if (!(self->unk_1AC > 0.0f)) {
        AvatarSwimSubmerged__StartKick(self);
    } else {
        CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_STROKE, thread);
        self->unk_1A4 = SWIM_STROKE;
    }
}

// Event in the middle of the dive: from here on it pushes the swimmer.
void MidDive(AvatarSwimSubmerged* self)
{
    self->unk_1E0 = 1.0f;
    self->mode->unk_560 = 1;
}

// Event at the end of the dive: the body is left with the pitch of the dive, then the same as after a stroke.
void CompleteDive(AvatarSwimSubmerged* self, int thread)
{
    self->mode->unk_5BC = 0;
    AvatarModeSwim__SetPitch((char*)self->mode, self->SwimDivePitch);
    if (!self->unk_1A8) {
        AvatarSwimSubmerged__StartGlide(self);
    } else if (!(self->unk_1AC > 0.0f)) {
        AvatarSwimSubmerged__StartKick(self);
    } else {
        CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_STROKE, thread);
        self->unk_1A4 = SWIM_STROKE;
    }
}

// Starts to kick. Releasing the button ends it.
void AvatarSwimSubmerged__StartKick(AvatarSwimSubmerged* self)
{
    int held = 1;
    self->unk_1A4 = SWIM_KICK;
    AvatarInputMap* inputs = &self->inputs;
    inputs->handlers[INPUT_SWIM][INPUT_PRESSED] = &self->on_104;
    inputs->handlers[INPUT_SWIM][INPUT_RELEASED] = &self->on_154;
    CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_KICK, 0);
    self->unk_1A8 = held;
}

// Starts to glide. Pressing the button starts a stroke.
void AvatarSwimSubmerged__StartGlide(AvatarSwimSubmerged* self)
{
    int held = 0;
    self->unk_1A4 = SWIM_GLIDE;
    AvatarInputMap* inputs = &self->inputs;
    inputs->handlers[INPUT_SWIM][INPUT_PRESSED] = &self->on_124;
    inputs->handlers[INPUT_SWIM][INPUT_RELEASED] = &self->on_114;
    CActor__SetAnimScriptVarInt((char*)self->avatar, "swimCommand", SWIM_GLIDE, 0);
    self->unk_1A8 = held;
}
}

static inline void SetForward(Vec3f& v, float speed)
{
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = speed;
}

// The wanted velocity in body space: the speeds unk_1C8 and unk_1CC forward for a kick and a stroke, unk_1DC along unk_1D0 for a
// dive, nothing before MidDive. unk_1B0 keeps the remaining stroke window for Step.
void AvatarSwimSubmerged::BeginStep(F32 dt)
{
    switch (unk_1A4) {
    case SWIM_GLIDE:
        mode->velocity.Set(0.0f, 0.0f, 0.0f);
        break;
    case SWIM_KICK:
        SetForward(mode->velocity, unk_1C8);
        break;
    case SWIM_STROKE:
        unk_1B0 = unk_1AC;
        SetForward(mode->velocity, unk_1CC);
        break;
    case SWIM_DIVE: {
        unk_1B0 = unk_1AC;
        Vec3f v = unk_1D0 * (unk_1DC * unk_1E0);
        mode->velocity = v;
        break;
    }
    }
    AvatarModeSwim__BeginStep(mode);
}

void AvatarSwimSubmerged::Step(F32 dt)
{
    if (unk_1A4 == SWIM_STROKE || unk_1A4 == SWIM_DIVE) unk_1AC = unk_1B0 - dt;
    AvatarModeSwim__Step((int)mode, dt);
}

// Button handler: with empty hands, picks up an object in front of the swimmer, within 1.5 units and 90 degrees to each side.
extern "C" void AvatarSwimSubmerged__TryPickUp(AvatarSwimSubmerged* self)
{
    CAvatar* avatar = self->avatar;
    if (avatar->inventory->handItem) return;
    if (!CAvatar__FindTarget(avatar, kClass_Pickup, -1, (char*)&avatar->unk_64D4, 1.5f, Rad(90.0f), 0, 1.0f)) return;
    avatar = self->avatar;
    if (((CPickup*)(CActor*)avatar->unk_64D4)->info->flags & PICKUP_BY_BUTTON)
        AvatarInteractState__Start((char*)&avatar->interactMode.state, INTERACT_PICK_UP);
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
    DebugDraw__Line_801BDA74(&a, &b, yellow);
    a.Set(pos->x, pos->y + 0.5f, pos->z);
    b.Set(pos->x, pos->y - 0.5f, pos->z);
    DebugDraw__Line_801BDA74(&a, &b, yellow);
    a.Set(pos->x, pos->y, pos->z + 0.5f);
    // The locals keep the order of the stores.
    float x = pos->x;
    float y = pos->y;
    b.Set(x, y, pos->z - 0.5f);
    DebugDraw__Line_801BDA74(&a, &b, yellow);
}
